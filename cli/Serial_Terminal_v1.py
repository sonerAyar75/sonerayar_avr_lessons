import sys
import os
from datetime import datetime

from PyQt5.QtWidgets import *
from PyQt5.QtCore import *
from PyQt5.QtGui import *

import serial
import serial.tools.list_ports

class SerialReader(QThread):
    data_received = pyqtSignal(str)

    def __init__(self, port):
        super().__init__()
        self.port = port
        self.running = True

    def run(self):
        while self.running and self.port.is_open:
            try:
                if self.port.in_waiting:
                    line = self.port.readline().decode('utf-8', errors='replace').strip()
                    if line:
                        self.data_received.emit(line)
            except:
                pass

    def stop(self):
        self.running = False

class CMLSerialTerminal(QMainWindow):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("CML - Cross Platform Serial Terminal by Soner Ayar")
        self.setGeometry(100, 100, 1100, 700)
        self.setMinimumSize(900, 600)

        # Serial --------------------------------
        self.serial_port = None
        self.reader_thread = None
        self.baud_rates = [9600, 19200, 38400, 57600, 115200, 250000]
        self.current_baud = 9600
        self.show_timestamp = False
        self.auto_scroll = True

        self.init_ui()
        self.refresh_ports()
        self.start_port_refresh_timer()

    def init_ui(self):
        central = QWidget()
        self.setCentralWidget(central)
        layout = QVBoxLayout(central)
        layout.setContentsMargins(10, 10, 10, 10)
        layout.setSpacing(8)

        # control bar -------------------------------
        control_bar = QHBoxLayout()
        layout.addLayout(control_bar)

        # Port ---------------------------------------
        self.port_combo = QComboBox()
        self.port_combo.setFixedWidth(80)
        self.port_combo.setFont(QFont("Consolas", 10))

        # control_bar.addWidget(QLabel("Port:"))
        control_bar.addWidget(self.port_combo)

        # < | > --------------------------------------
        """
        self.prev_btn = QPushButton("<")
        self.prev_btn.setFixedWidth(30)
        self.prev_btn.clicked.connect(self.prev_port)
        control_bar.addWidget(self.prev_btn)

        self.next_btn = QPushButton(">")
        self.next_btn.setFixedWidth(30)
        self.next_btn.clicked.connect(self.next_port)
        control_bar.addWidget(self.next_btn)
        """
        # Baud -----------------------------------
        self.baud_combo = QComboBox()
        for b in self.baud_rates:
            self.baud_combo.addItem(str(b))
        self.baud_combo.setCurrentText("9600")
        self.baud_combo.setFixedWidth(80)
        self.baud_combo.currentIndexChanged.connect(self.change_baud)
        # control_bar.addWidget(QLabel("Baud:"))
        control_bar.addWidget(self.baud_combo)
        
        # Connect / Disconnect -------------------
        self.connect_btn = QPushButton("Connect")
        self.connect_btn.setFixedWidth(80)
        self.connect_btn.clicked.connect(self.toggle_connection)
        control_bar.addWidget(self.connect_btn)
        
        control_bar.addSpacerItem(QSpacerItem(20, 20, QSizePolicy.Expanding, QSizePolicy.Minimum))

        # terminal --------------------------------
        self.terminal = QTextEdit()
        self.terminal.setFont(QFont("Consolas", 11))
        self.terminal.setReadOnly(True)
        self.terminal.setStyleSheet("background-color: #111; color: #0f0; border: 1px solid #333; border-radius: 5px;")
        layout.addWidget(self.terminal, 1)

        # input area ------------------------------
        input_bar = QHBoxLayout()
        layout.addLayout(input_bar)

        self.input_field = QTextEdit()
        self.input_field.setFixedHeight(30)
        self.input_field.setFont(QFont("Consolas", 11))
        self.input_field.setStyleSheet("background: #222; color: #0f0; border-radius: 5px;")
        input_bar.addWidget(self.input_field)

        # Send ------------------------------------
        self.send_btn = QPushButton("Send")
        self.send_btn.setFixedWidth(100)
        self.send_btn.clicked.connect(self.send_input)
        input_bar.addWidget(self.send_btn)

        # Enter -----------------------------------
        self.input_field.textChanged.connect(self.on_input_changed)
        self.input_field.installEventFilter(self)

        # welcome message -------------------------
        self.add_line("CML - Cross platform serial terminal (Python + PyQt5) - Soner Ayar")

        # TS --------------------------------------
        self.ts_btn = QPushButton("TS: OFF")
        self.ts_btn.setFixedWidth(80)
        self.ts_btn.clicked.connect(self.toggle_timestamp)
        control_bar.addWidget(self.ts_btn)

        # Clear -----------------------------------
        self.clear_btn = QPushButton("Clear")
        self.clear_btn.setFixedWidth(80)
        self.clear_btn.clicked.connect(self.clear_log)
        control_bar.addWidget(self.clear_btn)

        # Save ------------------------------------
        self.save_btn = QPushButton("Save Log")
        self.save_btn.setFixedWidth(90)
        self.save_btn.clicked.connect(self.save_log)
        control_bar.addWidget(self.save_btn)

        # Load
        """
        self.load_btn = QPushButton("Load Log")
        self.load_btn.setFixedWidth(90)
        self.load_btn.clicked.connect(self.load_log)
        control_bar.addWidget(self.load_btn)
        """

        # Copy -----------------------------------
        self.copy_btn = QPushButton("Copy All")
        self.copy_btn.setFixedWidth(90)
        self.copy_btn.clicked.connect(self.copy_all)
        control_bar.addWidget(self.copy_btn)

# functions---------------------------------------------------------------------------
    def eventFilter(self, obj, event):
        if obj == self.input_field and event.type() == event.KeyPress:
            if event.key() in (Qt.Key_Return, Qt.Key_Enter) and not event.modifiers():
                self.send_input()
                return True
        return super().eventFilter(obj, event)

    def on_input_changed(self):
        text = self.input_field.toPlainText()
        if '\n' in text:
            self.send_input()

    def refresh_ports(self):
        current = self.port_combo.currentText()
        self.port_combo.clear()
        ports = [p.device for p in serial.tools.list_ports.comports()]
        if not ports:
            ports = ["----"]
        self.port_combo.addItems(ports)
        if current in ports:
            self.port_combo.setCurrentText(current)

    """
    def prev_port(self):
        if self.serial_port is None:
            idx = (self.port_combo.currentIndex() - 1) % self.port_combo.count()
            self.port_combo.setCurrentIndex(idx)

    def next_port(self):
        if self.serial_port is None:
            idx = (self.port_combo.currentIndex() + 1) % self.port_combo.count()
            self.port_combo.setCurrentIndex(idx)
    """

    # TODO: Move TS, Save and Copy buttons to bottom
    # Make compact version
    
    def change_baud(self):
        if self.serial_port is None:
            self.current_baud = int(self.baud_combo.currentText())

    def toggle_connection(self):
        if self.serial_port is None:
            self.connect_port()
        else:
            self.disconnect_port()

    def connect_port(self):
        port = self.port_combo.currentText()
        if port == "No ports":
            self.add_line("No port available.")
            return
        try:
            self.serial_port = serial.Serial(port, self.current_baud, timeout=0.1)
            self.reader_thread = SerialReader(self.serial_port)
            self.reader_thread.data_received.connect(self.on_serial_data)
            self.reader_thread.start()
            self.add_line(f"Connected: {port} @ {self.current_baud}")
            self.connect_btn.setText("Disconnect")
            self.port_combo.setEnabled(False)
            self.baud_combo.setEnabled(False)
        except Exception as e:
            self.add_line(f"Failed: {e}")
            self.serial_port = None

    def disconnect_port(self):
        if self.reader_thread:
            self.reader_thread.stop()
            self.reader_thread.wait()
        if self.serial_port:
            try:
                self.serial_port.close()
            except:
                pass
        self.serial_port = None
        self.reader_thread = None
        self.add_line("Disconnected.")
        self.connect_btn.setText("Connect")
        self.port_combo.setEnabled(True)
        self.baud_combo.setEnabled(True)
    def on_serial_data(self, data):
        self.add_line(data, is_rx=True)

    def add_line(self, text, is_rx=False):
        timestamp = datetime.now().strftime("%H:%M:%S") if self.show_timestamp else ""
        prefix = f"[{timestamp}] " if timestamp else ("> " if not is_rx else "")
        line = f"{prefix}{text}"
        self.terminal.append(line)
        if self.auto_scroll:
            self.terminal.verticalScrollBar().setValue(self.terminal.verticalScrollBar().maximum())

    def send_input(self):
        text = self.input_field.toPlainText().strip()
        if not text:
            return
        if self.serial_port and self.serial_port.is_open:
            try:
                self.serial_port.write((text + "\n").encode('utf-8'))
                self.add_line(text)
            except Exception as e:
                self.add_line(f"TX error: {e}")
        else:
            self.add_line(f"Not connected: {text}")
        self.input_field.clear()

    def toggle_timestamp(self):
        self.show_timestamp = not self.show_timestamp
        self.ts_btn.setText(f"TS: {'ON' if self.show_timestamp else 'OFF'}")
        self.add_line(f"Timestamp {'ON' if self.show_timestamp else 'OFF'}")

    def clear_log(self):
        self.terminal.clear()

    def save_log(self):
        path, _ = QFileDialog.getSaveFileName(
            self, "Save Log",
            f"serial_log_{datetime.now().strftime('%Y%m%d_%H%M%S')}.txt",
            "Text Files (*.txt);;All Files (*)"
        )
        if path:
            try:
                with open(path, 'w', encoding='utf-8') as f:
                    f.write(self.terminal.toPlainText())
                self.add_line(f"Log saved: {os.path.basename(path)}")
            except Exception as e:
                self.add_line(f"Save failed: {e}")

    def load_log(self):
        path, _ = QFileDialog.getOpenFileName(
            self, "Load Log", "", "Text Files (*.txt);;All Files (*)"
        )
        if path:
            try:
                with open(path, 'r', encoding='utf-8') as f:
                    content = f.read()
                self.terminal.setPlainText(content)
                self.add_line(f"Loaded: {os.path.basename(path)}")
            except Exception as e:
                self.add_line(f"Load failed: {e}")

    def copy_all(self):
        clipboard = QApplication.clipboard()
        clipboard.setText(self.terminal.toPlainText())
        self.add_line("Log copied to clipboard.")

    def start_port_refresh_timer(self):
        self.timer = QTimer()
        self.timer.timeout.connect(self.refresh_ports)
        self.timer.start(1000)

    def closeEvent(self, event):
        self.disconnect_port()
        super().closeEvent(event)

# start...
if __name__ == "__main__":
    app = QApplication(sys.argv)
    app.setStyle("Fusion")
    window = CMLSerialTerminal()
    window.show()
    sys.exit(app.exec_())
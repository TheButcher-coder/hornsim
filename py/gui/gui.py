import sys
from pathlib import Path
from PySide6.QtWidgets import QApplication, QWidget, QVBoxLayout, QPushButton

sys.path.insert(0, str(Path(__file__).resolve().parent))

import proj as bem_core


class Window(QWidget):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("BEM GUI")

        self.btn_run = QPushButton("msh lesen")
        self.btn_run.clicked.connect(self.run)

        lay = QVBoxLayout(self)
        lay.addWidget(self.btn_run)

    def run(self):
        bem_core.read_mesh("/home/jagub/Dokumente/Uni/SC/num/proj/files")


if __name__ == "__main__":
    app = QApplication(sys.argv)
    w = Window()
    w.resize(250, 80)
    w.show()
    sys.exit(app.exec())
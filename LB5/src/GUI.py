import sys
import os
import glob
import subprocess
from PySide6.QtWidgets import (QApplication, QWidget, QVBoxLayout, QHBoxLayout,
                               QLineEdit, QPushButton, QLabel, QTextEdit,
                               QTextBrowser, QScrollArea, QFrame)
from PySide6.QtGui import QPixmap, QFont
from PySide6.QtCore import Qt

BINARY_NAME = "build/Aho-Korasick"

def get_resource_path(relative_path):
    try:
        base_path = sys._MEIPASS
    except Exception:
        base_path = os.path.abspath(".")
    return os.path.join(base_path, relative_path)

class AhoCorasickApp(QWidget):
    def __init__(self):
        super().__init__()
        self.pattern_inputs = []
        self.image_list = []
        self.current_image_index = -1
        self.initUI()

    def initUI(self):
        self.setWindowTitle("Aho-Corasick Automaton")
        self.resize(850, 650)
        self.setStyleSheet("background-color: #f8f9fa; color: #333333;")

        # Главный горизонтальный разделитель (Ввод слева, Визуализация справа)
        main_layout = QHBoxLayout(self)
        main_layout.setSpacing(20)

        # ================= СЛЕВА: ВВОД ДАННЫХ =================
        left_panel = QVBoxLayout()
        left_panel.setContentsMargins(10, 10, 10, 10)

        # Описание
        desc = QTextBrowser()
        desc.setFixedHeight(60)
        desc.setFrameShape(QFrame.NoFrame)
        desc.setStyleSheet("background-color: transparent; font-size: 12px; color: #666;")
        desc.setPlainText("Поиск подстрок с помощью алгоритма Ахо-Корасик. "
                          "Генерирует граф автомата на каждом шаге обхода текста.")
        left_panel.addWidget(desc)

        # Поле основного текста
        left_panel.addWidget(QLabel("<b>Основной текст (T):</b>"))
        self.text_input = QLineEdit(placeholderText="Введите текст для поиска...")
        self.text_input.setStyleSheet("padding: 8px; border: 1px solid #ccc; border-radius: 4px; background: white;")
        left_panel.addWidget(self.text_input)

        # Контейнер для паттернов с кнопкой добавления
        pattern_header = QHBoxLayout()
        pattern_header.addWidget(QLabel("<b>Паттерны (Шаблоны):</b>"))
        self.add_pattern_btn = QPushButton("+")
        self.add_pattern_btn.setFixedSize(28, 28)
        self.add_pattern_btn.setStyleSheet("background-color: #28a745; color: white; font-weight: bold; border-radius: 14px;")
        self.add_pattern_btn.clicked.connect(self.add_pattern_field)
        pattern_header.addWidget(self.add_pattern_btn, alignment=Qt.AlignRight)
        left_panel.addLayout(pattern_header)

        # Скролл-зона для динамических полей паттернов
        self.patterns_scroll = QScrollArea()
        self.patterns_scroll.setWidgetResizable(True)
        self.patterns_scroll.setFrameShape(QFrame.NoFrame)
        self.patterns_container = QWidget()
        self.patterns_layout = QVBoxLayout(self.patterns_container)
        self.patterns_layout.setContentsMargins(0, 0, 0, 0)
        self.patterns_layout.setSpacing(6)
        self.patterns_scroll.setWidget(self.patterns_container)
        left_panel.addWidget(self.patterns_scroll)

        # Инициализируем первое поле паттерна по умолчанию
        self.add_pattern_field()

        # Кнопка запуска
        self.run_btn = QPushButton("Запустить и визуализировать")
        self.run_btn.setFixedHeight(40)
        self.run_btn.setStyleSheet("background-color: #007bff; color: white; font-weight: bold; border-radius: 4px;")
        self.run_btn.clicked.connect(self.run_algorithm)
        left_panel.addWidget(self.run_btn)

        # Консольный вывод программы
        left_panel.addWidget(QLabel("<b>Результаты поиска (Вывод):</b>"))
        self.result_display = QTextEdit()
        self.result_display.setReadOnly(True)
        self.result_display.setStyleSheet("background-color: #ffffff; border: 1px solid #ccc; border-radius: 4px; font-family: monospace;")
        left_panel.addWidget(self.result_display)

        # ================= СПРАВА: ГАЛЕРЕЯ ГРАФОВ =================
        right_panel = QVBoxLayout()

        right_panel.addWidget(QLabel("<b>Пошаговая визуализация графа:</b>"))

        # Область отображения картинки
        self.image_viewer = QLabel("После успешного запуска здесь появятся этапы обработки бора.")
        self.image_viewer.setAlignment(Qt.AlignCenter)
        self.image_viewer.setStyleSheet("background-color: #ffffff; border: 1px solid #dee2e6; border-radius: 4px; color: #999;")

        # ИСПРАВЛЕНИЕ БАГА УВЕЛИЧЕНИЯ ОКНА:
        self.image_viewer.setMinimumSize(1, 1)  # Позволяет виджету сжиматься без ограничений
        self.image_viewer.setScaledContents(False) # Масштабированием мы управляем вручную ниже

        right_panel.addWidget(self.image_viewer, stretch=1)


        # Панель навигации по шагам
        nav_layout = QHBoxLayout()
        self.prev_btn = QPushButton("← Назад")
        self.prev_btn.setEnabled(False)
        self.prev_btn.setStyleSheet("padding: 6px; background-color: #6c757d; color: white; border-radius: 4px;")
        self.prev_btn.clicked.connect(self.show_prev_image)

        self.step_label = QLabel("Шаг: 0 / 0")
        self.step_label.setAlignment(Qt.AlignCenter)

        self.next_btn = QPushButton("Вперед →")
        self.next_btn.setEnabled(False)
        self.next_btn.setStyleSheet("padding: 6px; background-color: #6c757d; color: white; border-radius: 4px;")
        self.next_btn.clicked.connect(self.show_next_image)

        nav_layout.addWidget(self.prev_btn)
        nav_layout.addWidget(self.step_label, stretch=1)
        nav_layout.addWidget(self.next_btn)
        right_panel.addLayout(nav_layout)

        # Добавляем панели в главное окно
        main_layout.addLayout(left_panel, stretch=2)
        main_layout.addLayout(right_panel, stretch=3)

    def add_pattern_field(self):
        """Динамически добавляет новое поле ввода для паттерна."""
        field_layout = QHBoxLayout()
        new_input = QLineEdit(placeholderText=f"Паттерн #{len(self.pattern_inputs) + 1}")
        new_input.setStyleSheet("padding: 6px; border: 1px solid #ccc; border-radius: 4px; background: white;")

        field_layout.addWidget(new_input)
        self.patterns_layout.addWidget(new_input)
        self.pattern_inputs.append(new_input)

    def run_algorithm(self):
        """Собирает ввод, отправляет в C++ бинарник и обновляет галерею."""
        text = self.text_input.text().strip()
        if not text:
            self.result_display.setText("Ошибка: Основной текст не может быть пустым.")
            return

        # Собираем непустые паттерны
        patterns = [inp.text().strip() for inp in self.pattern_inputs if inp.text().strip()]
        if not patterns:
            self.result_display.setText("Ошибка: Добавьте хотя бы один паттерн.")
            return

        # Формируем строку ввода для QUESTION == 1
        # Формат: <Текст_Т> \n <Число_паттернов> \n <Паттерн_1> \n <Паттерн_2> ...
        input_data = f"{text}\n{len(patterns)}\n" + "\n".join(patterns) + "\n"

        algo_path = get_resource_path(BINARY_NAME)
        if not os.path.exists(algo_path) and not os.path.exists(algo_path + ".exe"):
            self.result_display.setText(f"Ошибка: Исполняемый файл '{BINARY_NAME}' не найден в корне.")
            return

        try:
            # Очищаем старые картинки перед новым прогоном
            if os.path.exists("png"):
                for f in glob.glob("png/*.png"):
                    try: os.remove(f)
                    except: pass

            process = subprocess.Popen(
                [algo_path],
                stdin=subprocess.PIPE,
                stdout=subprocess.PIPE,
                stderr=subprocess.PIPE,
                text=True
            )
            stdout, stderr = process.communicate(input=input_data)

            if stderr:
                self.result_display.setText(f"Ошибка выполнения:\n{stderr}")
                return

            self.result_display.setText(stdout if stdout.strip() else "Совпадений не найдено.")

            # Сканируем сгенерированные изображения
            self.load_generated_images()

        except Exception as e:
            self.result_display.setText(f"Критическая ошибка: {str(e)}")

    def load_generated_images(self):
        """Ищет файлы png/trie_step_*.png и инициализирует просмотрщик."""
        if not os.path.exists("png"):
            self.image_viewer.setText("Папка 'png' не создана программой.")
            return

        self.image_list = sorted(glob.glob("png/trie_step_*.png"))

        if not self.image_list:
            self.image_viewer.setText("Изображения не найдены. Убедитесь, что бинарник скомпилирован с флагом -DVIZ.")
            self.current_image_index = -1
            self.prev_btn.setEnabled(False)
            self.next_btn.setEnabled(False)
            self.step_label.setText("Шаг: 0 / 0")
            return

        self.current_image_index = 0
        self.update_image_display()

    def update_image_display(self):
        """Отрендеривает текущую картинку и обновляет состояние кнопок."""
        if 0 <= self.current_image_index < len(self.image_list):
            img_path = self.image_list[self.current_image_index]
            pixmap = QPixmap(img_path)

            # Защита от нулевых размеров при инициализации интерфейса
            viewer_size = self.image_viewer.size()
            if viewer_size.width() <= 1 or viewer_size.height() <= 1:
                viewer_size = self.size() # Если QLabel еще не отрендерился, берем размер окна

            # Масштабируем изображение под размеры QLabel с сохранением пропорций
            scaled_pixmap = pixmap.scaled(
                viewer_size,
                Qt.KeepAspectRatio,
                Qt.SmoothTransformation
            )
            self.image_viewer.setPixmap(scaled_pixmap)

            self.step_label.setText(f"Шаг: {self.current_image_index + 1} / {len(self.image_list)}")

            # Управление доступностью кнопок
            self.prev_btn.setEnabled(self.current_image_index > 0)
            self.next_btn.setEnabled(self.current_image_index < len(self.image_list) - 1)


    def show_prev_image(self):
        if self.current_image_index > 0:
            self.current_image_index -= 1
            self.update_image_display()

    def show_next_image(self):
        if self.current_image_index < len(self.image_list) - 1:
            self.current_image_index += 1
            self.update_image_display()

    def resizeEvent(self, event):
        """Перерасчет размера картинки при изменении размера окна пользователем."""
        super().resizeEvent(event)
        if self.image_list:
            self.update_image_display()

if __name__ == "__main__":
    app = QApplication(sys.argv)
    window = AhoCorasickApp()
    window.show()
    sys.exit(app.exec())
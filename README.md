# Лабораторная работа 10 - Файловый менеджер

Qt6-приложение для просмотра файловой системы и работы с данными проекта.
Программа использует `QFileSystemModel`, `QTreeView`, `QFile`, `QDir`,
`QFileInfo`, `QStorageInfo`, `QFileSystemWatcher`, текстовые и бинарные потоки,
а также JSON-сериализацию через `QJsonDocument`.

## Возможности

- Дерево каталогов с метаданными выбранного объекта.
- Контекстное меню: копирование, переименование, удаление и создание папки.
- Просмотр первых 100 строк текстового файла в UTF-8.
- Добавление, удаление и просмотр элементов проекта.
- Сохранение и загрузка проекта в JSON.
- Экспорт и импорт проекта в текстовом формате TXT.
- Экспорт и импорт проекта в бинарном формате FMD.
- Атомарное сохранение JSON через `QSaveFile`.
- Наблюдение за изменениями каталога и файла проекта.
- Сообщения об ошибках файла не найден, нет прав, диск заполнен и занятое имя.

## Требования

- Qt 6.12 или совместимая версия Qt 6.
- Компилятор C++17: MinGW, MSVC или GCC/Clang.
- CMake 3.16 и старше.

## Сборка в Windows

Через файл проекта Qt Creator:

```text
Откройте FileManagerDemo.pro в Qt Creator и соберите проект через кнопку Run.
```

Через qmake и MinGW:

```powershell
& "C:\Qt\6.12.0\mingw_64\bin\qmake.exe" FileManagerDemo.pro
& "C:\Qt\Tools\mingw1310_64\bin\mingw32-make.exe"
```

```powershell
cd C:\Users\ACER\Desktop\Laboratory10_FileManager
& "C:\Qt\Tools\CMake_64\bin\cmake.exe" -S . -B build `
  -G "Ninja" `
  -DCMAKE_PREFIX_PATH="C:/Qt/6.12.0/mingw_64" `
  -DCMAKE_CXX_COMPILER="C:/Qt/Tools/mingw1310_64/bin/g++.exe" `
  -DCMAKE_MAKE_PROGRAM="C:/Qt/Tools/Ninja/ninja.exe"
& "C:\Qt\Tools\CMake_64\bin\cmake.exe" --build build
```

Запуск исполняемого файла:

```powershell
.\build\FileManagerDemo.exe
```

Запуск приложений Qt в терминале может потребовать добавления
`C:\Qt\6.12.0\mingw_64\bin` в `PATH`.

## Сборка в Linux

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH=/путь/к/Qt/6.x/gcc_64
cmake --build build
./build/FileManagerDemo
```

## Сборка в macOS

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH=/путь/к/Qt/6.x/macos
cmake --build build
open build/FileManagerDemo.app
```

## Каталог данных приложения

Организация: `University`, приложение: `FileManagerDemo`.

| Система | Каталог AppDataLocation |
|---|---|
| Windows | `%APPDATA%\University\FileManagerDemo` или `%LOCALAPPDATA%\University\FileManagerDemo`, в зависимости от Qt-комплекта |
| Linux | `~/.local/share/University/FileManagerDemo` |
| macOS | `~/Library/Application Support/University/FileManagerDemo` |

По умолчанию данные сохраняются в `project.json` в этом каталоге.
Путь создается автоматически с помощью `QStandardPaths` и `QDir::mkpath`.
Тестовые файлы и файлы, созданные приложением, в Git не добавляются.

## Пример журнала

```text
[INIT] каталог данных: C:/Users/User/AppData/Roaming/University/FileManagerDemo
[WATCH] наблюдение за каталогом: C:/Users/User/Documents
[COPY] C:/Users/User/Documents/test.txt -> C:/Users/User/Desktop/test.txt
[RENAME] C:/Users/User/Documents/old.txt -> C:/Users/User/Documents/new.txt
[DELETE] удалено: C:/Users/User/Documents/temp.txt
[PROJECT] добавлен элемент: Подготовить отчет
[PROJECT] сохранён JSON: C:/Users/User/AppData/Roaming/University/FileManagerDemo/project.json
[PROJECT] восстановлен проект: C:/.../project.json
[TEXT] экспорт выполнен: C:/Users/User/Desktop/project.txt
[BINARY] экспорт выполнен: C:/Users/User/Desktop/project.fmd
```

## Контрольные вопросы

1. **Как показать дерево каталогов в окне?**  
   Создать `QFileSystemModel`, задать фильтр и корневой путь, передать модель в
   `QTreeView`, а через `setRootIndex(model->index(path))` выбрать показываемый узел.

2. **Как получить размер, даты и права файла, не открывая его?**  
   Использовать `QFileInfo`: методы `size()`, `lastModified()`, `birthTime()`,
   `isReadable()`, `isWritable()` и `isExecutable()` читают метаданные объекта.

3. **Как узнать свободное место на диске перед копированием?**  
   Создать `QStorageInfo` для пути назначения и проверить `isValid()` и
   `bytesAvailable()` перед копированием.

4. **Как скопировать файл и корректно обработать существующее назначение?**  
   Проверить источник, размер свободного места и наличие назначения.
   `QFile::copy()` не перезаписывает файл, поэтому при согласии пользователя
   существующий файл удаляется через `QFile::remove()`, после чего выполняется копирование.

5. **Как переименовать файл и не потерять данные при занятом имени?**  
   Сначала проверить `QFile::exists(target)`. Переименование выполняется через
   `QFile::rename()` только если назначения нет. При неудаче показывается содержательная ошибка.

6. **Как удалить каталог с содержимым и почему файловый метод не подходит?**  
   Для каталога применяется `QDir::removeRecursively()`, а не `QFile::remove()`.
   Файловый метод удаляет файл и не предназначен для рекурсивного удаления дерева.

7. **Как сохранить данные проекта в JSON и прочитать обратно?**  
   Создать `QJsonObject` и `QJsonArray`, преобразовать данные в `QJsonDocument`,
   сохранить байты и загрузить с помощью `QJsonDocument::fromJson()`.
   После разборки проверяются типы и версия формата.

8. **Как сделать сохранение надёжным при переполнении диска?**  
   Использовать `QSaveFile`: запись выполняется во временный файл, а `commit()`
   атомарно заменяет цель только после успешной фиксации. Открытие и commit проверяются отдельно.

9. **Как правильно выбрать место для файлов приложения на разных системах?**  
   Использовать `QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)`.
   Имя организации и приложения задаются до создания окна. Каталог создается через `QDir::mkpath()`.

10. **Как записать и прочитать текстовый файл с кириллицей?**  
    Открыть `QFile` в текстовом режиме и использовать `QTextStream` с
    `setEncoding(QStringConverter::Utf8)`.

11. **Как записать и прочитать бинарный файл, чтобы он читался в будущем?**  
    Использовать `QDataStream::setVersion(...)`, магическое число и номер версии
    формата, а при чтении проверять magic, версию, пределы количества элементов
    и `stream.status()`.

12. **Как отреагировать на изменение файла другой программой?**  
    Использовать `QFileSystemWatcher` и обработчики сигналов `directoryChanged`
    и `fileChanged`. После переименования или атомарной замены наблюдение повторно добавляется для нужного пути.

13. **Как показать контекстное меню на дереве?**  
    Установить `Qt::CustomContextMenu` и подключиться к
    `customContextMenuRequested(QPoint)`. Точку переводить в глобальные координаты
    через `m_tree->viewport()->mapToGlobal(pos)`, а действия идентифицировать указателями.

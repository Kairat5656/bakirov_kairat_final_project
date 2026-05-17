#include "main_window.h"

#include "find_replace_dialog.h"
#include "notepad_exception.h"
#include "text_transform.h"
#include "word_frequency_dialog.h"

#include <QAction>
#include <QByteArray>
#include <QCloseEvent>
#include <QColorDialog>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFont>
#include <QFontDialog>
#include <QIcon>
#include <QKeySequence>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QRegularExpression>
#include <QSettings>
#include <QStatusBar>
#include <QTextCharFormat>
#include <QTextCursor>
#include <QTextEdit>
#include <QToolBar>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , text_edit(new QTextEdit(this))
    , count_label(new QLabel(this))
    , position_label(new QLabel(this))
    , recent_files_menu(nullptr)
    , zoom_level(0)
    , bold_action(nullptr)
    , italic_action(nullptr)
    , underline_action(nullptr)
    , spell_highlighter(nullptr)
{
    setCentralWidget(text_edit);
    resize(900, 650);

    create_actions();
    create_menus();
    create_toolbar();
    create_status_bar();
    load_recent_files();
    load_startup_data();

    text_edit->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(text_edit, &QTextEdit::customContextMenuRequested, this, &MainWindow::show_custom_context_menu);
    connect(text_edit, &QTextEdit::textChanged, this, &MainWindow::update_status_bar);
    connect(text_edit, &QTextEdit::cursorPositionChanged, this, &MainWindow::update_status_bar);

    update_title();
    update_status_bar();
}

void MainWindow::closeEvent(QCloseEvent* event)
{
    if (maybe_save()) {
        event->accept();
    } else {
        event->ignore();
    }
}

void MainWindow::new_file()
{
    if (!maybe_save()) {
        return;
    }

    text_edit->clear();
    current_file.clear();
    text_edit->document()->setModified(false);
    update_title();
}

void MainWindow::open_file()
{
    try {
        if (!maybe_save()) {
            return;
        }

        QString path = QFileDialog::getOpenFileName(this, "Open File", QString(),
            "Text Files (*.txt);;HTML Files (*.html *.htm);;All Files (*)");
        if (path.isEmpty()) {
            return;
        }

        load_file(path);
    } catch (const notepad_exception& error) {
        QMessageBox::critical(this, "Error", error.what());
    }
}

void MainWindow::save_file()
{
    try {
        if (current_file.isEmpty()) {
            save_file_as();
            return;
        }

        write_file(current_file);
    } catch (const notepad_exception& error) {
        QMessageBox::critical(this, "Error", error.what());
    }
}

void MainWindow::save_file_as()
{
    try {
        QString path = QFileDialog::getSaveFileName(this, "Save File", current_file,
            "Text Files (*.txt);;HTML Files (*.html);;All Files (*)");
        if (path.isEmpty()) {
            return;
        }

        current_file = path;
        write_file(current_file);
    } catch (const notepad_exception& error) {
        QMessageBox::critical(this, "Error", error.what());
    }
}

void MainWindow::show_find_replace()
{
    FindReplaceDialog dialog(text_edit, this);
    dialog.exec();
}

void MainWindow::show_word_frequency()
{
    WordFrequencyDialog dialog(text_edit->toPlainText(), this);
    dialog.exec();
}

void MainWindow::update_status_bar()
{
    QString text = text_edit->toPlainText();
    QRegularExpression word_expression("[A-Za-z']+");
    int word_count = 0;
    auto matches = word_expression.globalMatch(text);
    while (matches.hasNext()) {
        matches.next();
        ++word_count;
    }

    int line_count = text_edit->document()->blockCount();
    count_label->setText(QString("Words: %1  Lines: %2").arg(word_count).arg(line_count));

    QTextCursor cursor = text_edit->textCursor();
    int line = cursor.blockNumber() + 1;
    int column = cursor.positionInBlock() + 1;
    position_label->setText(QString("Line: %1  Column: %2").arg(line).arg(column));
}

void MainWindow::show_custom_context_menu(const QPoint& position)
{
    QTextCursor cursor = text_edit->cursorForPosition(position);
    cursor.select(QTextCursor::WordUnderCursor);
    QString word = cursor.selectedText();

    QMenu* menu = text_edit->createStandardContextMenu();

    if (!word.isEmpty() && !spell_checker.is_correct(word)) {
        std::vector<std::string> fixes = spell_checker.suggestions(word);
        if (!fixes.empty()) {
            menu->insertSeparator(menu->actions().isEmpty() ? nullptr : menu->actions().first());
            for (const std::string& fix : fixes) {
                QAction* action = new QAction(QString::fromStdString(fix), menu);
                connect(action, &QAction::triggered, this, [this, cursor, fix]() mutable {
                    QTextCursor word_cursor = cursor;
                    word_cursor.insertText(QString::fromStdString(fix));
                });
                menu->insertAction(menu->actions().isEmpty() ? nullptr : menu->actions().first(), action);
            }
        }
    }

    menu->exec(text_edit->mapToGlobal(position));
    delete menu;
}

void MainWindow::check_spelling()
{
    if (spell_highlighter != nullptr) {
        spell_highlighter->rehighlight();
    }
    statusBar()->showMessage("Spell check finished", 2000);
}

void MainWindow::choose_font()
{
    bool ok = false;
    QFont font = QFontDialog::getFont(&ok, text_edit->currentFont(), this, "Choose Font");
    if (ok) {
        QTextCharFormat format;
        format.setFont(font);
        merge_format(format);
    }
}

void MainWindow::choose_text_color()
{
    QColor color = QColorDialog::getColor(text_edit->textColor(), this, "Choose Text Color");
    if (color.isValid()) {
        QTextCharFormat format;
        format.setForeground(color);
        merge_format(format);
    }
}

void MainWindow::zoom_in()
{
    text_edit->zoomIn(1);
    ++zoom_level;
}

void MainWindow::zoom_out()
{
    text_edit->zoomOut(1);
    --zoom_level;
}

void MainWindow::reset_zoom()
{
    text_edit->zoomIn(-zoom_level);
    zoom_level = 0;
}

void MainWindow::open_recent_file()
{
    QAction* action = qobject_cast<QAction*>(sender());
    if (action == nullptr) {
        return;
    }

    try {
        if (!maybe_save()) {
            return;
        }
        load_file(action->data().toString());
    } catch (const notepad_exception& error) {
        QMessageBox::critical(this, "Error", error.what());
    }
}

void MainWindow::create_actions()
{
    QAction* new_action = new QAction("New", this);
    new_action->setShortcut(QKeySequence::New);
    connect(new_action, &QAction::triggered, this, &MainWindow::new_file);
    addAction(new_action);

    QAction* open_action = new QAction("Open...", this);
    open_action->setShortcut(QKeySequence::Open);
    connect(open_action, &QAction::triggered, this, &MainWindow::open_file);
    addAction(open_action);

    QAction* save_action = new QAction("Save", this);
    save_action->setShortcut(QKeySequence::Save);
    connect(save_action, &QAction::triggered, this, &MainWindow::save_file);
    addAction(save_action);

    bold_action = new QAction(QIcon("data/images/bold.svg"), "Bold", this);
    bold_action->setCheckable(true);
    bold_action->setShortcut(QKeySequence::Bold);
    connect(bold_action, &QAction::triggered, this, [this](bool checked) {
        QTextCharFormat format;
        format.setFontWeight(checked ? QFont::Bold : QFont::Normal);
        merge_format(format);
    });

    italic_action = new QAction(QIcon("data/images/italic.svg"), "Italic", this);
    italic_action->setCheckable(true);
    italic_action->setShortcut(QKeySequence::Italic);
    connect(italic_action, &QAction::triggered, this, [this](bool checked) {
        QTextCharFormat format;
        format.setFontItalic(checked);
        merge_format(format);
    });

    underline_action = new QAction(QIcon("data/images/underline.svg"), "Underline", this);
    underline_action->setCheckable(true);
    underline_action->setShortcut(QKeySequence::Underline);
    connect(underline_action, &QAction::triggered, this, [this](bool checked) {
        QTextCharFormat format;
        format.setFontUnderline(checked);
        merge_format(format);
    });
}

void MainWindow::create_menus()
{
    QMenu* file_menu = menuBar()->addMenu("File");

    QAction* new_action = new QAction("New", this);
    new_action->setShortcut(QKeySequence::New);
    connect(new_action, &QAction::triggered, this, &MainWindow::new_file);
    file_menu->addAction(new_action);

    QAction* open_action = new QAction("Open...", this);
    open_action->setShortcut(QKeySequence::Open);
    connect(open_action, &QAction::triggered, this, &MainWindow::open_file);
    file_menu->addAction(open_action);

    QAction* save_action = new QAction("Save", this);
    save_action->setShortcut(QKeySequence::Save);
    connect(save_action, &QAction::triggered, this, &MainWindow::save_file);
    file_menu->addAction(save_action);

    QAction* save_as_action = new QAction("Save As...", this);
    save_as_action->setShortcut(QKeySequence::SaveAs);
    connect(save_as_action, &QAction::triggered, this, &MainWindow::save_file_as);
    file_menu->addAction(save_as_action);

    recent_files_menu = file_menu->addMenu("Recent Files");
    file_menu->addSeparator();

    QAction* exit_action = new QAction("Exit", this);
    exit_action->setShortcut(QKeySequence::Quit);
    connect(exit_action, &QAction::triggered, this, &QWidget::close);
    file_menu->addAction(exit_action);

    QMenu* edit_menu = menuBar()->addMenu("Edit");
    edit_menu->addAction("Undo", text_edit, &QTextEdit::undo, QKeySequence::Undo);
    edit_menu->addAction("Redo", text_edit, &QTextEdit::redo, QKeySequence::Redo);
    edit_menu->addSeparator();
    edit_menu->addAction("Cut", text_edit, &QTextEdit::cut, QKeySequence::Cut);
    edit_menu->addAction("Copy", text_edit, &QTextEdit::copy, QKeySequence::Copy);
    edit_menu->addAction("Paste", text_edit, &QTextEdit::paste, QKeySequence::Paste);
    edit_menu->addAction("Select All", text_edit, &QTextEdit::selectAll, QKeySequence::SelectAll);
    edit_menu->addSeparator();
    edit_menu->addAction("Find / Replace...", this, &MainWindow::show_find_replace, QKeySequence::Find);

    QMenu* transform_menu = menuBar()->addMenu("Transform");
    transform_menu->addAction("Uppercase", this, [this]() { apply_transform(TextTransform::to_uppercase); });
    transform_menu->addAction("Lowercase", this, [this]() { apply_transform(TextTransform::to_lowercase); });
    transform_menu->addAction("Capitalize", this, [this]() { apply_transform(TextTransform::capitalize_words); });
    transform_menu->addAction("Sentence Case", this, [this]() { apply_transform(TextTransform::sentence_case); });
    transform_menu->addAction("Swap Case", this, [this]() { apply_transform(TextTransform::swap_case); });

    QMenu* format_menu = menuBar()->addMenu("Format");
    format_menu->addAction(bold_action);
    format_menu->addAction(italic_action);
    format_menu->addAction(underline_action);
    format_menu->addSeparator();
    format_menu->addAction("Font...", this, &MainWindow::choose_font);
    format_menu->addAction("Text Color...", this, &MainWindow::choose_text_color);

    QMenu* tools_menu = menuBar()->addMenu("Tools");
    tools_menu->addAction("Check Spelling...", this, &MainWindow::check_spelling);
    tools_menu->addAction("Word Frequency...", this, &MainWindow::show_word_frequency);

    QMenu* view_menu = menuBar()->addMenu("View");
    view_menu->addAction("Zoom In", this, &MainWindow::zoom_in, QKeySequence::ZoomIn);
    view_menu->addAction("Zoom Out", this, &MainWindow::zoom_out, QKeySequence::ZoomOut);
    view_menu->addAction("Reset Zoom", this, &MainWindow::reset_zoom, QKeySequence("Ctrl+0"));

    update_recent_files_menu();
}

void MainWindow::create_toolbar()
{
    QToolBar* toolbar = addToolBar("Format");
    toolbar->addAction(bold_action);
    toolbar->addAction(italic_action);
    toolbar->addAction(underline_action);
}

void MainWindow::create_status_bar()
{
    statusBar()->addWidget(count_label);
    statusBar()->addPermanentWidget(position_label);
}

void MainWindow::load_startup_data()
{
    bool loaded = spell_checker.load_words("data/words.txt");
    spell_highlighter = new SpellCheckerHighlighter(text_edit->document(), &spell_checker);

    if (!loaded) {
        statusBar()->showMessage("Could not load data/words.txt", 5000);
    }
}

void MainWindow::update_title()
{
    if (current_file.isEmpty()) {
        setWindowTitle("Notepad");
    } else {
        setWindowTitle("Notepad: " + current_file);
    }
}

void MainWindow::apply_transform(QString (*transform)(const QString&))
{
    QTextCursor cursor = text_edit->textCursor();
    if (!cursor.hasSelection()) {
        cursor.select(QTextCursor::Document);
    }

    cursor.insertText(transform(cursor.selectedText()));
}

void MainWindow::merge_format(const QTextCharFormat& format)
{
    QTextCursor cursor = text_edit->textCursor();
    if (!cursor.hasSelection()) {
        cursor.select(QTextCursor::WordUnderCursor);
    }

    cursor.mergeCharFormat(format);
    text_edit->mergeCurrentCharFormat(format);
}

void MainWindow::load_file(const QString& path)
{
    if (!QFileInfo::exists(path)) {
        throw file_not_found_exception(path.toStdString());
    }

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        throw file_read_exception(path.toStdString());
    }

    QString content = QString::fromUtf8(file.readAll());
    if (path.endsWith(".html", Qt::CaseInsensitive) || path.endsWith(".htm", Qt::CaseInsensitive)) {
        text_edit->setHtml(content);
    } else {
        text_edit->setPlainText(content);
    }

    current_file = path;
    text_edit->document()->setModified(false);
    add_recent_file(path);
    update_title();
}

void MainWindow::write_file(const QString& path)
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        throw file_write_exception(path.toStdString());
    }

    QByteArray data;
    if (path.endsWith(".html", Qt::CaseInsensitive) || path.endsWith(".htm", Qt::CaseInsensitive)) {
        data = text_edit->toHtml().toUtf8();
    } else {
        data = text_edit->toPlainText().toUtf8();
    }

    if (file.write(data) == -1) {
        throw file_write_exception(path.toStdString());
    }

    text_edit->document()->setModified(false);
    add_recent_file(path);
    update_title();
    statusBar()->showMessage("File saved", 2000);
}

bool MainWindow::maybe_save()
{
    if (!text_edit->document()->isModified()) {
        return true;
    }

    QMessageBox::StandardButton answer = QMessageBox::question(this, "Notepad",
        "The document has unsaved changes. Do you want to save them?",
        QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);

    if (answer == QMessageBox::Save) {
        save_file();
        return !text_edit->document()->isModified();
    }
    if (answer == QMessageBox::Cancel) {
        return false;
    }

    return true;
}

void MainWindow::add_recent_file(const QString& path)
{
    recent_files.removeAll(path);
    recent_files.prepend(path);
    while (recent_files.size() > 5) {
        recent_files.removeLast();
    }

    save_recent_files();
    update_recent_files_menu();
}

void MainWindow::load_recent_files()
{
    QSettings settings;
    recent_files = settings.value("recentFiles").toStringList();
}

void MainWindow::save_recent_files()
{
    QSettings settings;
    settings.setValue("recentFiles", recent_files);
}

void MainWindow::update_recent_files_menu()
{
    if (recent_files_menu == nullptr) {
        return;
    }

    recent_files_menu->clear();
    for (const QString& path : recent_files) {
        QAction* action = recent_files_menu->addAction(path);
        action->setData(path);
        connect(action, &QAction::triggered, this, &MainWindow::open_recent_file);
    }

    if (recent_files.isEmpty()) {
        QAction* empty_action = recent_files_menu->addAction("No recent files");
        empty_action->setEnabled(false);
    }
}

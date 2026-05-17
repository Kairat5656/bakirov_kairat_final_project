#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include "spell_checker.h"
#include "spell_checker_highlighter.h"

#include <QMainWindow>
#include <QStringList>

class QAction;
class QLabel;
class QMenu;
class QTextEdit;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

protected:
    void closeEvent(QCloseEvent* event) override;

private slots:
    void new_file();
    void open_file();
    void save_file();
    void save_file_as();
    void show_find_replace();
    void show_word_frequency();
    void update_status_bar();
    void show_custom_context_menu(const QPoint& position);
    void check_spelling();
    void choose_font();
    void choose_text_color();
    void zoom_in();
    void zoom_out();
    void reset_zoom();
    void open_recent_file();

private:
    void create_actions();
    void create_menus();
    void create_toolbar();
    void create_status_bar();
    void load_startup_data();
    void update_title();
    void apply_transform(QString (*transform)(const QString&));
    void merge_format(const QTextCharFormat& format);
    void load_file(const QString& path);
    void write_file(const QString& path);
    bool maybe_save();
    void add_recent_file(const QString& path);
    void load_recent_files();
    void save_recent_files();
    void update_recent_files_menu();

    QTextEdit* text_edit;
    QLabel* count_label;
    QLabel* position_label;
    QMenu* recent_files_menu;

    QString current_file;
    QStringList recent_files;
    int zoom_level;

    QAction* bold_action;
    QAction* italic_action;
    QAction* underline_action;

    SpellChecker spell_checker;
    SpellCheckerHighlighter* spell_highlighter;
};

#endif

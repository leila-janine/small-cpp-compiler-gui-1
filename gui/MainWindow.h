#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>
#include <QFileDialog>
#include <QMessageBox>
#include <QTabWidget>
#include <QProcess>
#include <QDockWidget>

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void compileCode();
    void openFile();
    void saveFile();
    void showAboutDialog();
     void updateCompilationStage(const QString& stage, const QString& details);
     void clearCompilationOutput();

private:
     // Main widgets
     QWidget *centralWidget;
     QTextEdit *codeEditor;
     QTabWidget *outputTabs;
    
     // Output panels for each compilation stage
     QTextEdit *lexicalOutput;    // Tokenization results
     QTextEdit *syntaxOutput;     // AST visualization
     QTextEdit *semanticOutput;   // Type checking and scope analysis
     QTextEdit *irOutput;         // Intermediate representation
     QTextEdit *optimizeOutput;   // Optimization details
     QTextEdit *asmOutput;        // Final assembly output
     QTextEdit *errorOutput;      // Compilation errors
    
     // Status and controls
     QLabel *statusLabel;
     QLabel *lineColLabel;
     QPushButton *compileButton;
     QPushButton *openButton;
     QPushButton *saveButton;
     QPushButton *aboutButton;
    
     // Compilation process
     QProcess compilerProcess;
     QString currentFile;

    void setupUI();
     void setupConnections();
     void setupCompilationPanels();
     void setupDockWidgets();
    
     // Helper methods
     void appendToOutput(QTextEdit* output, const QString& text, bool isError = false);
     void highlightCurrentStage(const QString& stage);
};

#endif // MAINWINDOW_H
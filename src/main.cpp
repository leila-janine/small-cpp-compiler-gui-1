#include <QApplication>
#include <QMainWindow>
#include <QTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QFileDialog>
#include <QTextStream>
#include "compiler/Lexer.h"
#include "compiler/Parser.h"
#include "compiler/SemanticAnalyzer.h"
#include "compiler/CodeGen.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr) : QMainWindow(parent) {
        setWindowTitle("Simple C++ Compiler");
        resize(800, 600);

        QWidget *centralWidget = new QWidget(this);
        setCentralWidget(centralWidget);

        QVBoxLayout *layout = new QVBoxLayout(centralWidget);

        codeEditor = new QTextEdit(this);
        layout->addWidget(codeEditor);

        QPushButton *compileButton = new QPushButton("Compile", this);
        layout->addWidget(compileButton);

        connect(compileButton, &QPushButton::clicked, this, &MainWindow::compileCode);
    }

private slots:
    void compileCode() {
        QString code = codeEditor->toPlainText();
        if (code.isEmpty()) {
            QMessageBox::warning(this, "Warning", "Code editor is empty!");
            return;
        }

        Lexer lexer(code.toStdString());
        Parser parser(lexer.tokenize());
        SemanticAnalyzer semanticAnalyzer(parser.parse());

        if (semanticAnalyzer.hasErrors()) {
            QMessageBox::critical(this, "Compilation Error", semanticAnalyzer.getErrorMessages());
            return;
        }

        CodeGen codeGen(semanticAnalyzer.getAST());
        codeGen.generateCode();

        QMessageBox::information(this, "Success", "Compilation successful!");
    }

private:
    QTextEdit *codeEditor;
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    MainWindow mainWindow;
    mainWindow.show();
    return app.exec();
}
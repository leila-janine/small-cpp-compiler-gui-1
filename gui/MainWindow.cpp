#include "MainWindow.h"
#include <QVBoxLayout>
#include <QPushButton>
#include <QTextEdit>
#include <QTabBar>
#include <QMessageBox>
#include <QFileDialog>
#include <QProcess>
#include <QTextStream>
#include <QCoreApplication>
#include <QApplication>
#include <QDialog>
#include <QLabel>
#include <QDir> 

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setupUI();
    setupConnections();
}

MainWindow::~MainWindow() {
    // Clean up resources if needed
}

void MainWindow::setupUI() {
    setWindowTitle("C++ Compiler Development GUI");
    resize(1000, 700);
    setMinimumSize(800, 600);

    centralWidget = new QWidget(this);
    centralWidget->setObjectName("centralWidget");
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    QHBoxLayout *headerLayout = new QHBoxLayout();
    headerLayout->setSpacing(10);

    openButton = new QPushButton(QIcon(":/icons/open.png"), "Open", this);
    saveButton = new QPushButton(QIcon(":/icons/save.png"), "Save", this);
    compileButton = new QPushButton(QIcon(":/icons/compile.png"), "Compile", this);
    aboutButton = new QPushButton(QIcon(":/icons/info.png"), "About", this);
    
    compileButton->setObjectName("compileButton");
    aboutButton->setObjectName("aboutButton");
    
    headerLayout->addWidget(openButton);
    headerLayout->addWidget(saveButton);
    headerLayout->addWidget(aboutButton);
    headerLayout->addStretch();
    headerLayout->addWidget(compileButton);

    codeEditor = new QTextEdit(this);
    codeEditor->setFont(QFont("JetBrains Mono", 12));
    codeEditor->setLineWrapMode(QTextEdit::NoWrap);
    
    codeEditor->setPlaceholderText("Enter your C++ code here...\n\n"
                                   "Supported features:\n"
                                   "- Variable declarations (int)\n"
                                   "- Input/Output (cin/cout)\n"
                                   "- Basic arithmetic (+)\n"
                                   "- Single digit operations");

    QHBoxLayout *statusLayout = new QHBoxLayout();
    statusLayout->setSpacing(10);

    statusLabel = new QLabel("Ready", this);
    statusLabel->setFont(QFont("Segoe UI", 10));
    
    lineColLabel = new QLabel("Line: 1, Column: 1", this);
    lineColLabel->setFont(QFont("Segoe UI", 10));
    
    statusLayout->addWidget(statusLabel);
    statusLayout->addStretch();
    statusLayout->addWidget(lineColLabel);

    mainLayout->addLayout(headerLayout);
    mainLayout->addWidget(codeEditor);
    mainLayout->addLayout(statusLayout);

    setupCompilationPanels();
    setupDockWidgets();
}

void MainWindow::setupConnections() {
    connect(openButton, &QPushButton::clicked, this, &MainWindow::openFile);
    connect(saveButton, &QPushButton::clicked, this, &MainWindow::saveFile);
    connect(compileButton, &QPushButton::clicked, this, &MainWindow::compileCode);
    connect(aboutButton, &QPushButton::clicked, this, &MainWindow::showAboutDialog);
    
    connect(codeEditor, &QTextEdit::cursorPositionChanged, this, [this]() {
        QTextCursor cursor = codeEditor->textCursor();
        int line = cursor.blockNumber() + 1;
        int column = cursor.columnNumber() + 1;
        lineColLabel->setText(QString("Line: %1, Column: %2").arg(line).arg(column));
    });
}

void MainWindow::openFile() {
    QString fileName = QFileDialog::getOpenFileName(this,
        tr("Open Source File"), "",
        tr("C++ Files (*.cpp);;All Files (*)"));

    if (fileName.isEmpty())
        return;

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, tr("Error"),
                           tr("Cannot open file %1:\n%2.")
                           .arg(fileName)
                           .arg(file.errorString()));
        return;
    }

    QTextStream in(&file);
    codeEditor->setPlainText(in.readAll());
    statusLabel->setText("File loaded: " + fileName);
}

void MainWindow::saveFile() {
    QString fileName = QFileDialog::getSaveFileName(this,
        tr("Save Source File"), "",
        tr("C++ Files (*.cpp);;All Files (*)"));

    if (fileName.isEmpty())
        return;

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, tr("Error"),
                           tr("Cannot save file %1:\n%2.")
                           .arg(fileName)
                           .arg(file.errorString()));
        return;
    }

    QTextStream out(&file);
    out << codeEditor->toPlainText();
    statusLabel->setText("File saved: " + fileName);
}

void MainWindow::compileCode() {
    clearCompilationOutput(); 
    statusLabel->setText("Compiling...");

    QString tempFile = QDir::tempPath() + "/temp_compile.cpp";
    QFile file(tempFile);
    
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        appendToOutput(errorOutput, tr("Error: Could not create temporary file for compilation."), true);
        statusLabel->setText("Compilation failed");
        outputTabs->setCurrentWidget(errorOutput);
        return;
    }

    QTextStream out(&file);
    out << codeEditor->toPlainText();
    file.close();

    // Your build log shows compiler.exe is in the main build dir,
    // and small-cpp-compiler-gui.exe is ALSO in the main build dir.
    // So this path is correct.
    QString compilerPath = QCoreApplication::applicationDirPath() + "/compiler.exe";
    if (!QFile::exists(compilerPath)) {
        appendToOutput(errorOutput, 
            tr("CRITICAL ERROR: Compiler not found at: %1\nMake sure compiler.exe is in the 'build' directory.").arg(compilerPath), 
            true);
        statusLabel->setText("Compilation failed");
        outputTabs->setCurrentWidget(errorOutput);
        return;
    }

    QProcess compilerProcess;
    compilerProcess.start(compilerPath, QStringList() << QDir::toNativeSeparators(tempFile));
    
    if (!compilerProcess.waitForFinished(-1)) { // Wait indefinitely
        appendToOutput(errorOutput, tr("CRITICAL ERROR: Compiler process timed out or failed to start.\nError: %1").arg(compilerProcess.errorString()), true);
        statusLabel->setText("Compilation failed");
        outputTabs->setCurrentWidget(errorOutput);
        return;
    }

    if (compilerProcess.exitStatus() != QProcess::NormalExit || compilerProcess.exitCode() != 0) {
        appendToOutput(errorOutput, tr("CRITICAL ERROR: compiler.exe crashed or returned a non-zero exit code!\nExit Code: %1\nError: %2")
            .arg(compilerProcess.exitCode())
            .arg(QString(compilerProcess.readAllStandardError())), // Converted QByteArray to QString
            true);
        statusLabel->setText("Compilation failed");
        outputTabs->setCurrentWidget(errorOutput);
        return; 
    }

    QString stdOutput = compilerProcess.readAllStandardOutput();
    QString stdError = compilerProcess.readAllStandardError(); 

    if (stdOutput.isEmpty() && stdError.isEmpty()) {
         appendToOutput(errorOutput, tr("COMPILER SILENCE: compiler.exe ran successfully but produced NO output.\nThis is a buffering or crash issue inside the compiler."), true);
         statusLabel->setText("Compilation failed");
         outputTabs->setCurrentWidget(errorOutput);
         return;
    }
    
    QStringList lines = stdOutput.split('\n');
    QString currentStage = "";
    QString currentDetails = "";

    for (const QString &line : lines) {
        if (line.startsWith("STAGE:")) {
            if (!currentStage.isEmpty() && !currentDetails.isEmpty() && currentStage != "assembly") {
                updateCompilationStage(currentStage, currentDetails.trimmed());
            }
            currentStage = line.mid(6).trimmed().toLower();
            currentDetails = "";
        } else {
            currentDetails += line + "\n";
        }
    }
    
    if (!currentStage.isEmpty() && !currentDetails.isEmpty() && currentStage != "assembly") {
        updateCompilationStage(currentStage, currentDetails.trimmed());
    }

    QString asmFilePath = tempFile + ".asm";
    QFile asmFile(asmFilePath);
    if (asmFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&asmFile);
        QString asmContents = in.readAll();
        appendToOutput(asmOutput, asmContents, false);
        asmFile.close();
        statusLabel->setText("Compilation successful");
        outputTabs->setCurrentWidget(asmOutput);
    } else {
        appendToOutput(errorOutput, tr("--- COMPILATION SUCCEEDED, BUT FAILED TO READ .ASM FILE ---\nCheck path: %1").arg(asmFilePath), true);
        statusLabel->setText("Compilation failed");
        outputTabs->setCurrentWidget(errorOutput);
    }
}

void MainWindow::setupCompilationPanels() {
    outputTabs = new QTabWidget(this);
    outputTabs->setDocumentMode(true);
    outputTabs->setTabPosition(QTabWidget::South);

    lexicalOutput = new QTextEdit(this);
    syntaxOutput = new QTextEdit(this);
    semanticOutput = new QTextEdit(this);
    irOutput = new QTextEdit(this);
    optimizeOutput = new QTextEdit(this);
    asmOutput = new QTextEdit(this);
    errorOutput = new QTextEdit(this);

    for (auto* panel : {lexicalOutput, syntaxOutput, semanticOutput,
                         irOutput, optimizeOutput, asmOutput, errorOutput}) {
        panel->setReadOnly(true);
        panel->setFont(QFont("JetBrains Mono", 11));
    }

    outputTabs->addTab(lexicalOutput, "1. Lexical Analysis");
    outputTabs->addTab(syntaxOutput, "2. Syntax Analysis");
    outputTabs->addTab(semanticOutput, "3. Semantic Analysis");
    outputTabs->addTab(irOutput, "4. IR Generation");
    outputTabs->addTab(optimizeOutput, "5. Optimization");
    outputTabs->addTab(asmOutput, "6. Assembly");
    outputTabs->addTab(errorOutput, "Errors");
}

void MainWindow::setupDockWidgets() {
    QDockWidget *outputDock = new QDockWidget("Compilation Stages", this);
    outputDock->setObjectName("compilationDock");
    outputDock->setWidget(outputTabs);
    outputDock->setFeatures(QDockWidget::DockWidgetFloatable | QDockWidget::DockWidgetMovable);
    addDockWidget(Qt::BottomDockWidgetArea, outputDock);
}

void MainWindow::clearCompilationOutput() {
    lexicalOutput->clear();
    syntaxOutput->clear();
    semanticOutput->clear();
    irOutput->clear();
    optimizeOutput->clear();
    asmOutput->clear();
    errorOutput->clear();
    for (int i = 0; i < outputTabs->count(); ++i) {
        QTabBar *bar = outputTabs->tabBar();
        if (bar) bar->setTabTextColor(i, QColor()); 
    }
}

void MainWindow::appendToOutput(QTextEdit* output, const QString& text, bool isError) {
    if (!output) return;
    QTextCursor cursor(output->document());
    cursor.movePosition(QTextCursor::End);
    QTextCharFormat format;
    if (isError) format.setForeground(Qt::red);
    cursor.insertText(text + "\n", format);
    output->setTextCursor(cursor);
    output->ensureCursorVisible();
}

void MainWindow::highlightCurrentStage(const QString& stage) {
    QMap<QString, int> stageMap = {
        {"lexical", 0},
        {"syntax", 1},
        {"semantic", 2},
        {"ir", 3},
        {"optimize", 4},
        {"assembly", 5}
    };
    QString lower = stage.toLower();
    if (stageMap.contains(lower)) {
        int idx = stageMap[lower];
        outputTabs->setCurrentIndex(idx);
        QTabBar *bar = outputTabs->tabBar();
        if (bar) bar->setTabTextColor(idx, Qt::blue);
    }
}

void MainWindow::updateCompilationStage(const QString& stage, const QString& details) {
    if (stage.compare("lexical", Qt::CaseInsensitive) == 0) {
        appendToOutput(lexicalOutput, details, false);
    } else if (stage.compare("syntax", Qt::CaseInsensitive) == 0) {
        appendToOutput(syntaxOutput, details, false);
    } else if (stage.compare("semantic", Qt::CaseInsensitive) == 0) {
        appendToOutput(semanticOutput, details, false);
    } else if (stage.compare("ir", Qt::CaseInsensitive) == 0) {
        appendToOutput(irOutput, details, false);
    } else if (stage.compare("optimize", Qt::CaseInsensitive) == 0) {
        appendToOutput(optimizeOutput, details, false);
    } else if (stage.compare("assembly", Qt::CaseInsensitive) == 0) {
        appendToOutput(asmOutput, details, false);
    } else {
        appendToOutput(errorOutput, "Unknown stage '" + stage + "':\n" + details, true);
    }
    highlightCurrentStage(stage);
}

void MainWindow::showAboutDialog() {
    // Simple About Dialog
    QDialog *aboutDialog = new QDialog(this);
    aboutDialog->setWindowTitle("About C++ Compiler GUI");
    
    // --- THIS IS THE FIX ---
    // Corrected 'aboutGialog' to 'aboutDialog'
    QVBoxLayout *layout = new QVBoxLayout(aboutDialog);

    QLabel *title = new QLabel("Small C++ Compiler GUI");
    title->setFont(QFont("Segoe UI", 16, QFont::Bold));
    layout->addWidget(title, 0, Qt::AlignHCenter);

    QLabel *info = new QLabel("This is a development GUI for a custom C++ compiler.\n"
                              "It supports basic C++ features and shows all compilation stages.");
    info->setWordWrap(true);
    layout->addWidget(info, 0, Qt::AlignHCenter);

    QPushButton *okButton = new QPushButton("OK");
    connect(okButton, &QPushButton::clicked, aboutDialog, &QDialog::accept);
    layout->addWidget(okButton, 0, Qt::AlignHCenter);

    aboutDialog->setLayout(layout);
    aboutDialog->exec();
}
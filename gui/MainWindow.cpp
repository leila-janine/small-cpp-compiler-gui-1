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

    // Create and set up central widget with margins
    centralWidget = new QWidget(this);
    centralWidget->setObjectName("centralWidget");
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    // Header with buttons
    QHBoxLayout *headerLayout = new QHBoxLayout();
    headerLayout->setSpacing(10);

    // Create buttons with icons
    openButton = new QPushButton(QIcon(":/icons/open.png"), "Open", this);
    saveButton = new QPushButton(QIcon(":/icons/save.png"), "Save", this);
    compileButton = new QPushButton(QIcon(":/icons/compile.png"), "Compile", this);
    aboutButton = new QPushButton(QIcon(":/icons/info.png"), "About", this);
    
    compileButton->setObjectName("compileButton");
    aboutButton->setObjectName("aboutButton");
    
    // Add stretch to push buttons to the left
    headerLayout->addWidget(openButton);
    headerLayout->addWidget(saveButton);
    headerLayout->addWidget(aboutButton);
    headerLayout->addStretch();
    headerLayout->addWidget(compileButton);

    // Create code editor with line numbers
    codeEditor = new QTextEdit(this);
    codeEditor->setFont(QFont("JetBrains Mono", 12));
    codeEditor->setLineWrapMode(QTextEdit::NoWrap);
    
    // Set placeholder text
    codeEditor->setPlaceholderText("Enter your C++ code here...\n\n"
                                  "Supported features:\n"
                                  "- Variable declarations (int)\n"
                                  "- Input/Output (cin/cout)\n"
                                  "- Basic arithmetic (+)\n"
                                  "- Single digit operations");

    // Create status bar with modern look
    QHBoxLayout *statusLayout = new QHBoxLayout();
    statusLayout->setSpacing(10);

    statusLabel = new QLabel("Ready", this);
    statusLabel->setFont(QFont("Segoe UI", 10));
    
    // Add line and column counter
    lineColLabel = new QLabel("Line: 1, Column: 1", this);
    lineColLabel->setFont(QFont("Segoe UI", 10));
    
    statusLayout->addWidget(statusLabel);
    statusLayout->addStretch();
    statusLayout->addWidget(lineColLabel);

    // Add everything to main layout
    mainLayout->addLayout(headerLayout);
    mainLayout->addWidget(codeEditor);
    mainLayout->addLayout(statusLayout);

    // Setup compilation stage panels
    setupCompilationPanels();
    setupDockWidgets();
}

void MainWindow::setupConnections() {
    connect(openButton, &QPushButton::clicked, this, &MainWindow::openFile);
    connect(saveButton, &QPushButton::clicked, this, &MainWindow::saveFile);
    connect(compileButton, &QPushButton::clicked, this, &MainWindow::compileCode);
    connect(aboutButton, &QPushButton::clicked, this, &MainWindow::showAboutDialog);
    
    // Track cursor position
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
    // Save current code to a temporary file
    QString tempFile = QDir::tempPath() + "/temp_compile.cpp";
    QFile file(tempFile);
    
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, tr("Error"), tr("Could not create temporary file for compilation"));
        return;
    }

    // Write the current code to the temp file
    QTextStream out(&file);
    out << codeEditor->toPlainText();
    file.close();

    // Get the path to our compiler which should be in the same directory as our GUI
    QString compilerPath = QCoreApplication::applicationDirPath() + "/compiler.exe";
    if (!QFile::exists(compilerPath)) {
        QMessageBox::critical(this, tr("Error"), 
            tr("Compiler not found at: %1\nMake sure to copy compiler.exe to the same directory as the GUI.").arg(compilerPath));
        return;
    }

    // Run our compiler on the temp file
    QProcess compilerProcess;
    statusLabel->setText("Compiling...");
    compilerProcess.start(compilerPath, QStringList() << tempFile);
    compilerProcess.waitForFinished();

    QString output = compilerProcess.readAllStandardOutput();
    QString error = compilerProcess.readAllStandardError();

    // Route results into the stage tabs instead of an ad-hoc results panel
    if (!error.isEmpty()) {
        appendToOutput(errorOutput, QString("Compilation Error:\n") + error, true);
        statusLabel->setText("Compilation failed");
        outputTabs->setCurrentWidget(errorOutput);
        int errIndex = outputTabs->indexOf(errorOutput);
        if (errIndex >= 0) outputTabs->tabBar()->setTabTextColor(errIndex, Qt::red);
    } else if (!output.isEmpty()) {
        appendToOutput(asmOutput, QString("Compilation Output:\n") + output, false);
        statusLabel->setText("Compilation successful");
        outputTabs->setCurrentWidget(asmOutput);
    } else {
        appendToOutput(asmOutput, "Compilation successful with no output.", false);
        statusLabel->setText("Compilation successful");
        outputTabs->setCurrentWidget(asmOutput);
    }
}

void MainWindow::setupCompilationPanels() {
    // Create output tabs
    outputTabs = new QTabWidget(this);
    outputTabs->setDocumentMode(true);
    outputTabs->setTabPosition(QTabWidget::South);

    // Create output panels for each stage
    lexicalOutput = new QTextEdit(this);
    syntaxOutput = new QTextEdit(this);
    semanticOutput = new QTextEdit(this);
    irOutput = new QTextEdit(this);
    optimizeOutput = new QTextEdit(this);
    asmOutput = new QTextEdit(this);
    errorOutput = new QTextEdit(this);

    // Configure all output panels
    for (auto* panel : {lexicalOutput, syntaxOutput, semanticOutput,
                       irOutput, optimizeOutput, asmOutput, errorOutput}) {
        panel->setReadOnly(true);
        panel->setFont(QFont("JetBrains Mono", 11));
    }

    // Add tabs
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
        appendToOutput(errorOutput, details, false);
    }
    highlightCurrentStage(stage);
}
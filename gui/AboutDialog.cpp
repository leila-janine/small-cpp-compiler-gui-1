#include "MainWindow.h"
#include <QDialog>
#include <QVBoxLayout>
#include <QLabel>
#include <QTextEdit>
#include <QPushButton>
#include <QString>

void MainWindow::showAboutDialog() {
    QDialog* aboutDialog = new QDialog(this);
    aboutDialog->setWindowTitle("About Small C++ Compiler");
    aboutDialog->setMinimumWidth(600);
    
    QVBoxLayout* layout = new QVBoxLayout(aboutDialog);
    
    QLabel* titleLabel = new QLabel("Small C++ Compiler", aboutDialog);
    titleLabel->setStyleSheet("font-size: 18pt; font-weight: bold; color: #2c3e50; margin-bottom: 10px;");
    
    QTextEdit* infoText = new QTextEdit(aboutDialog);
    infoText->setReadOnly(true);
    infoText->setStyleSheet("QTextEdit { background-color: #f5f6fa; border: none; }");
    
    QString info = R"(
<h2>Project Overview</h2>
<p>A simple C++ compiler that translates C++ source code into executable machine code. This compiler implements a subset of C++ features and serves as an educational tool for understanding compiler design and the compilation process.</p>

<h3>Implementation Steps</h3>
<ul>
<li>✓ Language Subset Definition: Basic data types and control structures</li>
<li>✓ Lexical Analyzer: Using Flex for tokenization</li>
<li>✓ Parser: Using Bison for AST construction</li>
<li>✓ Semantic Analyzer: Type safety and scope resolution</li>
<li>✓ Intermediate Representation: Three-address code format</li>
<li>✓ Basic Optimization</li>
<li>✓ Code Generation: Assembly output</li>
<li>✓ Error Handling: All compilation stages</li>
</ul>

<h3>Supported Features</h3>
<h4>Data Types:</h4>
<ul>
<li>Integer variables</li>
<li>Single-digit arithmetic</li>
</ul>

<h4>Operations:</h4>
<ul>
<li>Variable declaration (int x;)</li>
<li>Variable initialization (int x = 5;)</li>
<li>Input operations (cin >> x;)</li>
<li>Output operations (cout << x;)</li>
<li>Addition of single-digit numbers</li>
</ul>

<h4>Compiler Phases:</h4>
<ul>
<li>Lexical Analysis: Tokenization of source code</li>
<li>Syntax Analysis: AST construction</li>
<li>Semantic Analysis: Type checking</li>
<li>Intermediate Code Generation: Three-address code</li>
<li>Code Generation: Target code generation</li>
</ul>

<h4>Error Handling:</h4>
<ul>
<li>Lexical errors (invalid tokens)</li>
<li>Syntax errors (invalid grammar)</li>
<li>Semantic errors (type mismatches)</li>
<li>Detailed error reporting</li>
</ul>

<h4>Example Usage:</h4>
<pre>
// Variable declaration
int x;

// Input
cin >> x;

// Arithmetic and output
int y = x + 5;
cout << y;
</pre>
)";
    
    infoText->setHtml(info);
    
    QPushButton* closeButton = new QPushButton("Close", aboutDialog);
    closeButton->setStyleSheet("QPushButton { padding: 8px 16px; }");
    connect(closeButton, &QPushButton::clicked, aboutDialog, &QDialog::accept);
    
    layout->addWidget(titleLabel);
    layout->addWidget(infoText);
    layout->addWidget(closeButton, 0, Qt::AlignRight);
    
    aboutDialog->exec();
    delete aboutDialog;
}
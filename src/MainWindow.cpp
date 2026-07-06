#include "MainWindow.h"
#include "ui_MainWindow.h"
#include "Controller.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_controller(new Controller(this))
{
    ui->setupUi(this);

    // 连接前端UI信号到Controller槽
    connect(ui->actionButton, &QPushButton::clicked, m_controller, &Controller::onActionTriggered);
    // 连接Controller信号到前端UI槽
    connect(m_controller, &Controller::updateUI, this, &MainWindow::onUpdateUI);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onUpdateUI(const QString &data)
{
    ui->dataLabel->setText(data);
}

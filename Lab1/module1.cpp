#include "module1.h"
#include "ui_module1.h"
#include <QDialog>

namespace {
  class Module1Dialog : public QDialog {
    Q_OBJECT

  public:
    explicit Module1Dialog(QWidget *parent = nullptr);
    ~Module1Dialog() override;

    int value() const;

  private slots:
    void onScroll(int value);

  private:
    Ui::Module1Dialog *ui;
  };

  Module1Dialog::Module1Dialog(QWidget *parent) 
    : QDialog(parent)
    , ui(new Ui::Module1Dialog)
  {
    ui->setupUi(this);
    ui->scrollBar->setRange(1, 100);
    connect(ui->scrollBar, &QScrollBar::valueChanged, this, &Module1Dialog::onScroll);
    connect(ui->okButton, &QPushButton::clicked, this, &Module1Dialog::accept);
    connect(ui->cancelButton, &QPushButton::clicked, this, &Module1Dialog::reject);
    onScroll(ui->scrollBar->value());
  }

  Module1Dialog::~Module1Dialog()
  {
      delete ui;
  }

  int Module1Dialog::value() const
  {
      return ui->scrollBar->value();
  }

  void Module1Dialog::onScroll(int value)
  {
      ui->valueLabel->setText(QString::number(value));
  }
}

int FUNC_WORK1(QWidget *parent)
{
    Module1Dialog dialog(parent);
    if(dialog.exec() == QDialog::Accepted) {
        return dialog.value();
    }
    return 0;
}

#include "module1.moc"
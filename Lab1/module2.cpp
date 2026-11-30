#include "module2.h"
#include "utils.h"
#include "ui_module2.h"
#include <QDialog>



namespace {
  class Module2Dialog : public QDialog {
    Q_OBJECT

  public:
    explicit Module2Dialog(QWidget *parent = nullptr);
    ~Module2Dialog() override;

  private slots:
    void onNext();

  private:
    Ui::Module2Dialog *ui;
  };

  Module2Dialog::Module2Dialog(QWidget *parent) 
    : QDialog(parent)
    , ui(new Ui::Module2Dialog)
  {
    ui->setupUi(this);
    connect(ui->nextButton, &QPushButton::clicked, this, &Module2Dialog::onNext);
    connect(ui->cancelButton, &QPushButton::clicked, this, &QDialog::reject);
  }

  Module2Dialog::~Module2Dialog()
  {
      delete ui;
  }

  void Module2Dialog::onNext()
  {
      done(RESULT_NEXT);
  }
}

int FUNC_WORK2(QWidget *parent)
{
    Module2Dialog dialog(parent);
    return dialog.exec();
}

#include "module2.moc"
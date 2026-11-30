#include "module3.h"
#include "utils.h"
#include "ui_module3.h"
#include <QDialog>



namespace {
  class Module3Dialog : public QDialog {
    Q_OBJECT

  public:
    explicit Module3Dialog(QWidget *parent = nullptr);
    ~Module3Dialog() override;

  private slots:
    void onOk();
    void onPrev();

  private:
    Ui::Module3Dialog *ui;
  };

  Module3Dialog::Module3Dialog(QWidget *parent) 
    : QDialog(parent)
    , ui(new Ui::Module3Dialog)
  {
    ui->setupUi(this);
    connect(ui->okButton, &QPushButton::clicked, this, &Module3Dialog::onOk);
    connect(ui->previousButton, &QPushButton::clicked, this, &Module3Dialog::onPrev);
    connect(ui->cancelButton, &QPushButton::clicked, this, &QDialog::reject);
  }

  Module3Dialog::~Module3Dialog()
  {
      delete ui;
  }

  void Module3Dialog::onOk()
  {
      done(RESULT_OK);
  }

  void Module3Dialog::onPrev()
  {
      done(RESULT_PREV);
  }
}

int FUNC_WORK3(QWidget *parent)
{
    Module3Dialog dialog(parent);
    return dialog.exec();
}

#include "module3.moc"
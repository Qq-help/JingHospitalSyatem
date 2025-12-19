#ifndef LOGINVIEW_H
#define LOGINVIEW_H

#include <QWidget>

namespace Ui {
class LoginView;
}

class LoginView : public QWidget
{
    Q_OBJECT

public:
    explicit LoginView(QWidget *parent = nullptr);
    ~LoginView();

signals:
    void loginRequested(const QString &username, const QString &password);

private slots:
    void onBtSignInClicked();

private:
    Ui::LoginView *ui;
};

#endif

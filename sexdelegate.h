#ifndef SEXDELEGATE_H  // 头文件保护宏（必须加）
#define SEXDELEGATE_H

#include <QStyledItemDelegate>
#include <QPainter>
#include <QApplication>
#include <QStyle>

class SexDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit SexDelegate(QObject *parent = nullptr)
        : QStyledItemDelegate(parent) {}

    void paint(QPainter *painter, const QStyleOptionViewItem &option,
               const QModelIndex &index) const override
    {
        int sexValue = index.data(Qt::DisplayRole).toInt();
        QString sexText = (sexValue == 1) ? "男" : "女";

        QStyleOptionViewItem opt = option;
        initStyleOption(&opt, index);
        opt.text = sexText;
        QApplication::style()->drawControl(QStyle::CE_ItemViewItem, &opt, painter);
    }
};

#endif // SEXDELEGATE_H  // 头文件保护宏（必须加）

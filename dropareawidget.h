#ifndef DROPAREAWIDGET_H
#define DROPAREAWIDGET_H

#include <QObject>
#include <QWidget>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QMimeData>
#include <QDropEvent>
#include <QLabel>
#include <QVBoxLayout>
class DropAreaWidget : public QWidget
{
    Q_OBJECT
public:
    explicit DropAreaWidget(QWidget *parent = nullptr);

protected:
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dropEvent(QDropEvent *event) override;

private:
    QTreeWidget *m_dropTree = nullptr;
    QTreeWidgetItem* copyTreeWidgetItem(QTreeWidgetItem *source);
signals:

public slots:
};

#endif // DROPAREAWIDGET_H

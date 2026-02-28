#ifndef DRAGDROPTREEWIDGET_H
#define DRAGDROPTREEWIDGET_H
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QVBoxLayout>
#include <QWidget>
#include <QMimeData>
#include <QDrag>
#include <QDropEvent>
#include <QMouseEvent>
#include <QObject>

class dragdroptreewidget : public QTreeWidget
{
    Q_OBJECT
public:
    explicit dragdroptreewidget(QWidget* parent = nullptr);
protected:

    void startDrag(Qt::DropActions supportedActions) override;

private:
    void initTestData();
    void dropEvent(QDropEvent *event) override;
};

#endif // DRAGDROPTREEWIDGET_H

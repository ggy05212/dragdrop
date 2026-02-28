#include "dragdroptreewidget.h"
#include <QTreeWidgetItem>
#include <QMimeData>
#include <QDrag>
dragdroptreewidget::dragdroptreewidget(QWidget* parent):QTreeWidget (parent)
{
    setDragEnabled(true);
    setAcceptDrops(true);
    setDropIndicatorShown(true);   // 显示拖放位置指示器
    setSelectionMode(QAbstractItemView::SingleSelection); // 单选模式
    setDragDropMode(QAbstractItemView::InternalMove);     // 内部移动模式
    initTestData();
}

void dragdroptreewidget::initTestData()
{
    // 设置列数和表头
    setColumnCount(1);
    setHeaderLabel("可拖放的树节点");

    // 创建一级节点
    QTreeWidgetItem *root1 = new QTreeWidgetItem(this, QStringList() << "节点1");
    QTreeWidgetItem *root2 = new QTreeWidgetItem(this, QStringList() << "节点2");
    QTreeWidgetItem *root3 = new QTreeWidgetItem(this, QStringList() << "节点3");
    Q_UNUSED(root3);
    // 为节点1添加子节点
    new QTreeWidgetItem(root1, QStringList() << "节点1-1");
    new QTreeWidgetItem(root1, QStringList() << "节点1-2");

    // 为节点2添加子节点
    new QTreeWidgetItem(root2, QStringList() << "节点2-1");
    new QTreeWidgetItem(root2, QStringList() << "节点2-2");

    // 展开所有节点
    expandAll();
}

void dragdroptreewidget::startDrag(Qt::DropActions supportedActions)
{
    Q_UNUSED(supportedActions);
    // 获取当前选中的节点
    QTreeWidgetItem *selectedItem = currentItem();
    if (!selectedItem)
        return;

    // 创建MimeData存储拖拽数据（这里简化为节点文本）
    QMimeData *mimeData = new QMimeData;
    mimeData->setText(selectedItem->text(0));

    // 创建拖拽对象
    QDrag *drag = new QDrag(this);
    drag->setMimeData(mimeData);

    // 执行拖拽（仅允许移动操作）
    drag->exec(Qt::MoveAction);
}

void dragdroptreewidget::dropEvent(QDropEvent *event)
{
    // 获取源节点（被拖拽的节点）和目标节点（放置的节点）
          QTreeWidgetItem *sourceItem = currentItem();
          QTreeWidgetItem *targetItem = itemAt(event->pos());

          // 合法性校验：源/目标节点为空、源节点等于目标节点，都忽略
          if (!sourceItem || !targetItem || sourceItem == targetItem)
          {
              event->ignore();
              return;
          }

          // 禁止将节点拖入自己的子节点中（避免循环引用）
          QTreeWidgetItem *parentCheck = sourceItem;
          while (parentCheck)
          {
              if (parentCheck == targetItem)
              {
                  event->ignore();
                  return;
              }
              parentCheck = parentCheck->parent();
          }

          // 获取源节点的父节点（根节点的父节点为invisibleRootItem）
          QTreeWidgetItem *sourceParent = sourceItem->parent() ? sourceItem->parent() : invisibleRootItem();
          // 获取目标节点的父节点
          QTreeWidgetItem *targetParent = targetItem->parent() ? targetItem->parent() : invisibleRootItem();

          // 移除源节点
          sourceParent->removeChild(sourceItem);

          // ===== 核心逻辑：设置拖放后的位置 =====
          // 方式1：将源节点添加为目标节点的子节点（默认）
          targetItem->addChild(sourceItem);
          targetItem->setExpanded(true); // 展开目标节点

          // 方式2：将源节点添加为目标节点的同级节点（取消注释即可切换）
          // int targetIndex = targetParent->indexOfChild(targetItem);
          // targetParent->insertChild(targetIndex + 1, sourceItem);

          event->accept();
      }

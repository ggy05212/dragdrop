#include "dropareawidget.h"

DropAreaWidget::DropAreaWidget(QWidget *parent) : QWidget(parent)
{
  setAcceptDrops(true);

  // 美化放置区域
        setStyleSheet(R"(
            DropAreaWidget {
                border: 2px dashed #666;
                background-color: #f8f8f8;
            }
            DropAreaWidget:hover {
                border-color: #2196F3;
                background-color: #f0f8ff;
            }
        )");

        // 布局：放置区内部也放一个QTreeWidget来显示拖入的节点
        QVBoxLayout *layout = new QVBoxLayout(this);
        layout->setContentsMargins(20, 20, 20, 20);

        QLabel *titleLabel = new QLabel("放置区域（保留原层级）", this);
        titleLabel->setAlignment(Qt::AlignCenter);
        layout->addWidget(titleLabel);

        // 用于显示拖入节点的树控件
        m_dropTree = new QTreeWidget(this);
        m_dropTree->setColumnCount(1);
        m_dropTree->setHeaderLabel("已拖入的节点");
        layout->addWidget(m_dropTree);
}

void DropAreaWidget::dragEnterEvent(QDragEnterEvent *event)
{
    // 只接受自定义的节点数据
     if (event->mimeData()->hasFormat("application/x-treewidget-item"))
     {
         event->acceptProposedAction();
         event->setDropAction(Qt::CopyAction);
     }
}

void DropAreaWidget::dropEvent(QDropEvent *event)
{
    const QMimeData *mimeData = event->mimeData();
       if (!mimeData->hasFormat("application/x-treewidget-item"))
       {
           event->ignore();
           return;
       }

       // 从MimeData中取出源节点指针
       QTreeWidgetItem *sourceItem = nullptr;
       const QByteArray &data = mimeData->data("application/x-treewidget-item");
       if (data.size() == sizeof(QTreeWidgetItem*))
       {
           memcpy(&sourceItem, data.constData(), sizeof(QTreeWidgetItem*));
       }

       if (!sourceItem)
       {
           event->ignore();
           return;
       }

       // 核心：递归复制节点及其所有子节点（保留层级）
       QTreeWidgetItem *copiedItem = copyTreeWidgetItem(sourceItem);

       // 将复制后的节点添加到放置区的树控件中
       m_dropTree->addTopLevelItem(copiedItem);
       m_dropTree->expandAll(); // 展开所有节点，方便查看层级

       event->acceptProposedAction();
}

QTreeWidgetItem *DropAreaWidget::copyTreeWidgetItem(QTreeWidgetItem *source)
{
    if (!source) return nullptr;

       // 复制当前节点
       QTreeWidgetItem *newItem = new QTreeWidgetItem();
       newItem->setText(0, source->text(0));
       newItem->setIcon(0, source->icon(0));

       // 递归复制所有子节点
       for (int i = 0; i < source->childCount(); ++i)
       {
           QTreeWidgetItem *child = source->child(i);
           QTreeWidgetItem *newChild = copyTreeWidgetItem(child);
           newItem->addChild(newChild);
       }

       return newItem;
}

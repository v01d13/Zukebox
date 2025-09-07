#include "icon_utils.h"
#include <QPixmap>
#include <QPainter>

QIcon recolorIcon(const QIcon &icon, const QSize &size, const QColor &color) {
    QPixmap pixmap = icon.pixmap(size);
    QPixmap newPixmap(pixmap.size());
    newPixmap.fill(Qt::transparent);

    QPainter painter(&newPixmap);
    painter.setCompositionMode(QPainter::CompositionMode_Source);
    painter.fillRect(newPixmap.rect(), Qt::transparent);

    painter.setCompositionMode(QPainter::CompositionMode_SourceOver);
    painter.drawPixmap(0, 0, pixmap);

    painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
    painter.fillRect(newPixmap.rect(), color);
    painter.end();

    return QIcon(newPixmap);
}

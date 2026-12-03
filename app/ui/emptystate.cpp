/***

  KLIP Video Editor - based on Olive Non-Linear Video Editor
  Copyright (C) 2026 Utkarsh

  This program is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program.  If not, see <http://www.gnu.org/licenses/>.

***/

#include "emptystate.h"

#include <QEvent>
#include <QPainter>

namespace olive {

EmptyStateOverlay::EmptyStateOverlay(QWidget *target, bool sibling) :
  QWidget(sibling ? target->parentWidget() : target),
  target_(target)
{
  setAttribute(Qt::WA_TransparentForMouseEvents);
  setGeometry(sibling ? target->geometry() : target->rect());
  target->installEventFilter(this);
  hide();
}

void EmptyStateOverlay::SetContent(const QIcon &icon, const QString &title, const QString &hint)
{
  icon_ = icon;
  title_ = title;
  hint_ = hint;
  update();
}

bool EmptyStateOverlay::eventFilter(QObject *o, QEvent *e)
{
  if (o == target_ && (e->type() == QEvent::Resize || e->type() == QEvent::Move || e->type() == QEvent::Show)) {
    setGeometry(target_ == parentWidget() ? target_->rect() : target_->geometry());
    raise();
  }
  return false;
}

void EmptyStateOverlay::paintEvent(QPaintEvent *)
{
  QPainter p(this);
  p.setRenderHint(QPainter::Antialiasing);

  QColor text = palette().text().color();

  if (opaque_) {
    p.fillRect(rect(), palette().window());
  }

  if (framed_) {
    QColor frame = text;
    frame.setAlpha(45);
    p.setPen(QPen(frame, 1, Qt::DashLine));
    p.setBrush(Qt::NoBrush);
    p.drawRoundedRect(QRectF(rect()).adjusted(8.5, 8.5, -8.5, -8.5), 6, 6);
  }

  const int fh = fontMetrics().height();
  const int icon_size = icon_.isNull() ? 0 : fh * 3;
  QFont title_font = font();
  title_font.setPointSizeF(title_font.pointSizeF() * 1.15);
  const int title_h = QFontMetrics(title_font).height();
  const int total = icon_size + (icon_size ? fh / 2 : 0) + title_h + (hint_.isEmpty() ? 0 : fh + fh / 4);
  int y = (height() - total) / 2;

  if (icon_size) {
    p.setOpacity(0.55);
    p.drawPixmap((width() - icon_size) / 2, y, icon_.pixmap(icon_size, icon_size));
    p.setOpacity(1.0);
    y += icon_size + fh / 2;
  }

  QColor title_color = text;
  title_color.setAlpha(190);
  p.setPen(title_color);
  p.setFont(title_font);
  p.drawText(QRect(0, y, width(), title_h), Qt::AlignHCenter | Qt::AlignTop, title_);
  y += title_h + fh / 4;

  if (!hint_.isEmpty()) {
    QColor hint_color = text;
    hint_color.setAlpha(120);
    p.setPen(hint_color);
    p.setFont(font());
    p.drawText(QRect(0, y, width(), fh), Qt::AlignHCenter | Qt::AlignTop, hint_);
  }
}

}

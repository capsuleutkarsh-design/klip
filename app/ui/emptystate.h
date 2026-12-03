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

#ifndef EMPTYSTATE_H
#define EMPTYSTATE_H

#include <QIcon>
#include <QWidget>

namespace olive {

/**
 * @brief Centred icon + title + hint drawn over another widget while it has nothing to show
 * ("Import media to begin"). Follows the target's size and lets mouse events and drops through.
 */
class EmptyStateOverlay : public QWidget
{
public:
  /// Covers target. With sibling=true it is created next to target (in target's parent) and
  /// follows its geometry - needed when target is a QSplitter, which would adopt it as a pane.
  explicit EmptyStateOverlay(QWidget *target, bool sibling = false);

  void SetContent(const QIcon &icon, const QString &title, const QString &hint);

  /// Dashed rounded frame around the message (used on the timeline as a drop zone)
  void SetFramed(bool e) { framed_ = e; update(); }

  /// Fill the background (hides whatever is underneath)
  void SetOpaque(bool e) { opaque_ = e; update(); }

protected:
  bool eventFilter(QObject *o, QEvent *e) override;
  void paintEvent(QPaintEvent *e) override;

private:
  QWidget *target_;
  QIcon icon_;
  QString title_;
  QString hint_;
  bool framed_ = false;
  bool opaque_ = false;
};

}

#endif // EMPTYSTATE_H

/***

  KLIP Video Editor - based on Olive Non-Linear Video Editor
  Copyright (C) 2022 Olive Team, 2026 Utkarsh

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

#ifndef EFFECTSBROWSER_H
#define EFFECTSBROWSER_H

#include <QLineEdit>
#include <QTreeWidget>
#include <QWidget>

#include "timeline/timelineundogeneral.h"

namespace olive {

class ClipBlock;
class Node;

/**
 * @brief Premiere-style browser of every transition and effect.
 *
 * Search to filter, double-click to apply to the selected clips, or drag onto the timeline.
 */
class EffectsBrowser : public QWidget
{
  Q_OBJECT
public:
  explicit EffectsBrowser(QWidget *parent = nullptr);

  /// MIME type of a dragged effect/transition; the payload is the node ID (UTF-8)
  static const QString kMimeType;

  /// The library's prototype for this node ID, or nullptr
  static const Node *FindInLibrary(const QString &id);

  /// True if the node ID is a transition rather than an effect
  static bool IsTransition(const QString &id);

  /// True if this effect can go on this clip (video effects on video clips, audio on audio)
  static bool EffectFitsClip(const QString &id, ClipBlock *clip);

  /// Inserts the effect at the start of each clip's effect chain (video effects on video clips,
  /// audio effects on audio clips). One undo step. Returns how many clips got it.
  static int ApplyEffect(const QString &id, const QVector<ClipBlock*> &clips);

  /// Adds the transition on the given cut(s) of each clip. One undo step. Returns false if the
  /// ID isn't a transition or there were no clips.
  static bool ApplyTransition(const QString &id, const QVector<ClipBlock*> &clips,
                              TimelineAddDefaultTransitionCommand::Edge edge);

  void Retranslate();

private:
  void Populate();
  void Filter(const QString &text);
  void ItemActivated(QTreeWidgetItem *item);

  QLineEdit *search_;
  QTreeWidget *tree_;

};

}

#endif // EFFECTSBROWSER_H

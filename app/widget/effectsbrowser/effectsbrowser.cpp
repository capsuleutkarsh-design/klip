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

#include "effectsbrowser.h"

#include <QHeaderView>
#include <QMap>
#include <QMimeData>
#include <QVBoxLayout>

#include "core.h"
#include "node/block/clip/clip.h"
#include "node/block/transition/transition.h"
#include "node/factory.h"
#include "node/nodeundo.h"
#include "node/project/sequence/sequence.h"
#include "panel/panelmanager.h"
#include "panel/timeline/timeline.h"
#include "ui/icons/icons.h"

namespace olive {

const QString EffectsBrowser::kMimeType = QStringLiteral("application/x-klip-node-id");

namespace {

// Puts the node ID on the drag so the timeline knows what was dropped
class EffectsTree : public QTreeWidget
{
protected:
  virtual QStringList mimeTypes() const override
  {
    return {EffectsBrowser::kMimeType};
  }

  virtual QMimeData *mimeData(const QList<QTreeWidgetItem*> items) const override
  {
    if (items.isEmpty()) {
      return nullptr;
    }
    const QString id = items.first()->data(0, Qt::UserRole).toString();
    if (id.isEmpty()) {
      return nullptr;
    }
    QMimeData *m = new QMimeData();
    m->setData(EffectsBrowser::kMimeType, id.toUtf8());
    m->setText(items.first()->text(0));
    return m;
  }
};

QVector<ClipBlock*> SelectedClips()
{
  QVector<ClipBlock*> clips;
  if (TimelinePanel *p = PanelManager::instance()->MostRecentlyFocused<TimelinePanel>()) {
    for (Block *b : p->timeline_widget()->GetSelectedBlocks()) {
      if (ClipBlock *c = dynamic_cast<ClipBlock*>(b)) {
        clips.append(c);
      }
    }
  }
  return clips;
}

}

EffectsBrowser::EffectsBrowser(QWidget *parent) :
  QWidget(parent)
{
  QVBoxLayout *layout = new QVBoxLayout(this);
  layout->setContentsMargins(0, 0, 0, 0);
  layout->setSpacing(4);

  search_ = new QLineEdit();
  search_->setClearButtonEnabled(true);
  connect(search_, &QLineEdit::textChanged, this, &EffectsBrowser::Filter);
  layout->addWidget(search_);

  tree_ = new EffectsTree();
  tree_->setHeaderHidden(true);
  tree_->setDragEnabled(true);
  tree_->setDragDropMode(QAbstractItemView::DragOnly);
  tree_->setSelectionMode(QAbstractItemView::SingleSelection);
  tree_->setAnimated(true);
  connect(tree_, &QTreeWidget::itemActivated, this, &EffectsBrowser::ItemActivated);
  layout->addWidget(tree_);

  Populate();
  Retranslate();
}

void EffectsBrowser::Retranslate()
{
  search_->setPlaceholderText(tr("Search effects and transitions..."));
  tree_->setToolTip(tr("Double-click to apply to the selected clips, or drag onto the timeline"));
}

const Node *EffectsBrowser::FindInLibrary(const QString &id)
{
  for (Node *n : NodeFactory::GetLibrary()) {
    if (n->id() == id) {
      return n;
    }
  }
  return nullptr;
}

bool EffectsBrowser::IsTransition(const QString &id)
{
  const Node *n = FindInLibrary(id);
  return n && n->Category().contains(Node::kCategoryTransition);
}

bool EffectsBrowser::EffectFitsClip(const QString &id, ClipBlock *clip)
{
  const Node *n = FindInLibrary(id);
  Track *track = clip ? clip->track() : nullptr;
  return n && track
      && ((track->type() == Track::kVideo && (n->GetFlags() & Node::kVideoEffect))
          || (track->type() == Track::kAudio && (n->GetFlags() & Node::kAudioEffect)));
}

void EffectsBrowser::Populate()
{
  tree_->clear();

  auto folder = [this](QTreeWidgetItem *parent, const QString &name) {
    QTreeWidgetItem *f = parent ? new QTreeWidgetItem(parent, {name}) : new QTreeWidgetItem(tree_, {name});
    f->setFlags(Qt::ItemIsEnabled);
    QFont bold = f->font(0);
    bold.setBold(true);
    f->setFont(0, bold);
    return f;
  };

  QTreeWidgetItem *transitions = folder(nullptr, tr("Video Transitions"));
  QTreeWidgetItem *video = folder(nullptr, tr("Video Effects"));
  QTreeWidgetItem *audio = folder(nullptr, tr("Audio Effects"));
  QMap<QString, QTreeWidgetItem*> video_categories;

  for (Node *n : NodeFactory::GetLibrary()) {
    if (n->GetFlags() & Node::kDontShowInCreateMenu) {
      continue;
    }

    QTreeWidgetItem *parent = nullptr;
    const bool transition = n->Category().contains(Node::kCategoryTransition);
    if (transition) {
      parent = transitions;
    } else if (n->GetFlags() & Node::kVideoEffect) {
      const QString cat = Node::GetCategoryName(n->Category().isEmpty() ? Node::kCategoryUnknown : n->Category().first());
      if (!video_categories.contains(cat)) {
        video_categories.insert(cat, folder(video, cat));
      }
      parent = video_categories.value(cat);
    } else if (n->GetFlags() & Node::kAudioEffect) {
      parent = audio;
    } else {
      continue;
    }

    QTreeWidgetItem *item = new QTreeWidgetItem(parent, {n->Name()});
    item->setData(0, Qt::UserRole, n->id());
    item->setToolTip(0, n->Description());
    item->setIcon(0, transition ? icon::ToolTransition : icon::AddEffect);
    item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsDragEnabled);
  }

  tree_->sortItems(0, Qt::AscendingOrder);
  // Keep the top-level order fixed (transitions, video, audio) rather than alphabetical
  tree_->insertTopLevelItem(0, tree_->takeTopLevelItem(tree_->indexOfTopLevelItem(transitions)));
  tree_->insertTopLevelItem(1, tree_->takeTopLevelItem(tree_->indexOfTopLevelItem(video)));
  tree_->insertTopLevelItem(2, tree_->takeTopLevelItem(tree_->indexOfTopLevelItem(audio)));
  transitions->setExpanded(true);
  video->setExpanded(true);
}

void EffectsBrowser::Filter(const QString &text)
{
  // Show leaves whose name matches; show folders that still have something visible
  std::function<bool(QTreeWidgetItem*)> apply = [&](QTreeWidgetItem *item) {
    if (item->childCount() == 0) {
      const bool match = item->data(0, Qt::UserRole).isValid() && item->text(0).contains(text, Qt::CaseInsensitive);
      item->setHidden(!match);
      return match;
    }
    bool any = false;
    for (int i = 0; i < item->childCount(); i++) {
      any |= apply(item->child(i));
    }
    item->setHidden(!any);
    if (!text.isEmpty() && any) {
      item->setExpanded(true);
    }
    return any;
  };

  for (int i = 0; i < tree_->topLevelItemCount(); i++) {
    apply(tree_->topLevelItem(i));
  }
}

void EffectsBrowser::ItemActivated(QTreeWidgetItem *item)
{
  const QString id = item->data(0, Qt::UserRole).toString();
  if (id.isEmpty()) {
    return;
  }

  const QVector<ClipBlock*> clips = SelectedClips();

  if (IsTransition(id)) {
    // Also make it the Transition tool's choice
    Core::instance()->SetSelectedTransitionObject(id);
    if (clips.isEmpty()) {
      Core::instance()->ShowStatusBarMessage(tr("Transition tool will now use \"%1\". Select clips to add it to their cuts.").arg(item->text(0)), 5000);
    } else {
      ApplyTransition(id, clips, TimelineAddDefaultTransitionCommand::kAllEdges);
    }
  } else {
    if (clips.isEmpty()) {
      Core::instance()->ShowStatusBarMessage(tr("Select one or more clips in the timeline first, or drag \"%1\" onto a clip.").arg(item->text(0)), 5000);
    } else {
      const int n = ApplyEffect(id, clips);
      Core::instance()->ShowStatusBarMessage(n > 0
          ? tr("Added \"%1\" to %n clip(s).", nullptr, n).arg(item->text(0))
          : tr("\"%1\" doesn't apply to the selected clips (video effects need video clips, audio effects audio clips).").arg(item->text(0)), 5000);
    }
  }
}

int EffectsBrowser::ApplyEffect(const QString &id, const QVector<ClipBlock*> &clips)
{
  MultiUndoCommand *command = new MultiUndoCommand();
  int applied = 0;
  QString name;

  for (ClipBlock *clip : clips) {
    Node *n = EffectFitsClip(id, clip) ? NodeFactory::CreateFromID(id) : nullptr;
    if (!n) {
      continue;
    }
    name = n->Name();

    // Same wiring as the Parameter Editor's "add effect" button: the new node goes between the
    // clip and whatever fed it, and gets its own position in the clip's node graph
    NodeInput clip_input = clip->GetEffectInput();
    command->add_child(new NodeAddCommand(clip->parent(), n));
    command->add_child(new NodeSetPositionCommand(n, clip, clip->GetNodePositionInContext(clip)));
    command->add_child(new NodeSetPositionCommand(clip, clip, clip->GetNodePositionInContext(clip) + QPointF(1, 0)));
    if (clip_input.IsConnected()) {
      Node *prev = clip_input.GetConnectedOutput();
      command->add_child(new NodeEdgeRemoveCommand(prev, clip_input));
      command->add_child(new NodeEdgeAddCommand(prev, n->GetEffectInput()));
    }
    command->add_child(new NodeEdgeAddCommand(n, clip_input));
    applied++;
  }

  if (applied == 0) {
    delete command;
    return 0;
  }

  Core::instance()->undo_stack()->push(command, tr("Added %1").arg(name));
  return applied;
}

bool EffectsBrowser::ApplyTransition(const QString &id, const QVector<ClipBlock*> &clips,
                                     TimelineAddDefaultTransitionCommand::Edge edge)
{
  if (clips.isEmpty() || !IsTransition(id) || !clips.first()->track() || !clips.first()->track()->sequence()) {
    return false;
  }

  const rational timebase = clips.first()->track()->sequence()->GetVideoParams().frame_rate_as_time_base();
  Core::instance()->undo_stack()->push(new TimelineAddDefaultTransitionCommand(clips, timebase, id, edge),
                                       tr("Added %1").arg(NodeFactory::GetNameFromID(id)));
  return true;
}

}

/***

  Prismatte - based on Olive Non-Linear Video Editor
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

// Regression tests for saving projects as OpenTimelineIO (olive-editor/olive#2354)

#include <QDir>
#include <QFile>

#include "node/block/clip/clip.h"
#include "node/block/gap/gap.h"
#include "node/block/transition/crossdissolve/crossdissolvetransition.h"
#include "node/project.h"
#include "node/project/folder/folder.h"
#include "node/project/sequence/sequence.h"
#include "task/project/saveotio/saveotio.h"
#include "testutil.h"

#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h> // HeapValidate; last, its macros clash with OTIO headers
#endif


namespace olive {

static Sequence *AddSequence(Project &project, const QString &name)
{
  Sequence *seq = new Sequence();
  seq->setParent(&project);
  seq->SetLabel(name);
  seq->set_default_parameters();
  seq->add_default_nodes();
  FolderAddChild(project.root(), seq).redo_now();

  // Video: clip, gap, clip, with a crossfade between the gap and the second clip's in
  Track *v = seq->track_list(Track::kVideo)->GetTrackAt(0);
  ClipBlock *a = new ClipBlock(); a->setParent(&project); a->set_length_and_media_out(2); v->AppendBlock(a);
  GapBlock *g = new GapBlock();   g->setParent(&project); g->set_length_and_media_out(1); v->AppendBlock(g);
  ClipBlock *b = new ClipBlock(); b->setParent(&project); b->set_length_and_media_out(3); v->AppendBlock(b);
  CrossDissolveTransition *t = new CrossDissolveTransition(); t->setParent(&project);
  t->set_length_and_media_out(1); v->InsertBlockBefore(t, b);

  // Audio: a single shorter clip, so the exporter has to pad it
  Track *au = seq->track_list(Track::kAudio)->GetTrackAt(0);
  ClipBlock *c = new ClipBlock(); c->setParent(&project); c->set_length_and_media_out(1); au->AppendBlock(c);

  return seq;
}

// Saves several times, then checks the heap: the old double free didn't always crash at once
static bool SaveAs(Project &project, const QString &name)
{
  QString path = QDir::temp().filePath(name);
  bool ok = true;
  for (int i = 0; i < 10 && ok; i++) {
    QFile::remove(path);
    project.set_filename(path);
    SaveOTIOTask task(&project);
    ok = task.Start() && QFile::exists(path);
  }
  QFile::remove(path);
#ifdef _WIN32
  ok = ok && HeapValidate(GetProcessHeap(), 0, nullptr);
#endif
  return ok;
}


OLIVE_ADD_TEST(SaveOneSequence)
{
  ColorManager::SetUpDefaultConfig();
  Project project;
  project.Initialize();
  AddSequence(project, "One");

  OLIVE_ASSERT(SaveAs(project, "prismatte-otio-one.otio"));

  OLIVE_TEST_END;
}

OLIVE_ADD_TEST(SaveTwoSequences)
{
  ColorManager::SetUpDefaultConfig();
  Project project;
  project.Initialize();
  AddSequence(project, "First");
  AddSequence(project, "Second");

  OLIVE_ASSERT(SaveAs(project, "prismatte-otio-two.otio"));

  OLIVE_TEST_END;
}

}

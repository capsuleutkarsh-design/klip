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

#include "node/factory.h"
#include "node/filter/klip/klipeffects.h"
#include "testutil.h"

namespace olive {

// Every KLIP effect must be creatable from its saved ID (how projects load it and how the effects
// menu creates it), be a video effect on "tex_in", and survive copy (duplicate/paste)
OLIVE_ADD_TEST(KlipEffectsRegistered)
{
  NodeFactory::Initialize();

  const char *ids[] = {"glow", "sharpen", "vignette", "filmgrain", "vhs", "letterbox", "coloradjust",
                       "chromaticaberration", "lensdistortion", "camerashake", "stmap"};

  for (const char *id : ids) {
    QString full = QStringLiteral("com.klipvideoeditor.effect.%1").arg(id);
    Node *n = NodeFactory::CreateFromID(full);
    OLIVE_ASSERT(n);
    OLIVE_ASSERT(dynamic_cast<KlipEffect*>(n));
    OLIVE_ASSERT(n->id() == full);
    OLIVE_ASSERT(n->GetFlags() & Node::kVideoEffect);
    OLIVE_ASSERT(n->GetEffectInputID() == KlipEffect::kTextureInput);
    OLIVE_ASSERT(!n->Name().isEmpty());

    Node *c = n->copy();
    OLIVE_ASSERT(c && c->id() == full);
    delete c;
    delete n;
  }

  OLIVE_TEST_END;
}

}

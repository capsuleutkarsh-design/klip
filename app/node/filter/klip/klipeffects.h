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

#ifndef KLIPEFFECTS_H
#define KLIPEFFECTS_H

#include "node/node.h"

namespace olive {

/**
 * @brief Base for KLIP's shader video effects: one GLSL file in :/shaders plus a few parameters.
 *
 * The effect reads "tex_in". Every parameter added with AddParam() reaches the shader as a uniform
 * of the same name; "resolution_in" (pixels) and "time_in" (seconds) are always provided.
 */
class KlipEffect : public Node
{
  Q_OBJECT
public:
  virtual QVector<CategoryID> Category() const override { return {category_}; }
  virtual void Retranslate() override;
  virtual void Value(const NodeValueRow &value, const NodeGlobals &globals, NodeValueTable *table) const override;
  virtual ShaderCode GetShaderCode(const ShaderRequest &request) const override;

  static const QString kTextureInput;

protected:
  KlipEffect(const QString &shader, CategoryID category);

  void AddParam(const QString &id, NodeValue::Type type, const QVariant &def, const char *name,
                const QStringList &combo = {}, double min = qQNaN(), double max = qQNaN());

private:
  struct Param { QString id; const char *name; QStringList combo; };
  QString shader_;
  CategoryID category_;
  QVector<Param> params_;
};

// No Q_OBJECT here: moc doesn't expand macros, and nothing needs per-class meta objects
// (tr() resolves to KlipEffect's translation context).
#define KLIP_EFFECT(Class) \
  class Class : public KlipEffect \
  { \
  public: \
    Class(); \
    NODE_DEFAULT_FUNCTIONS(Class) \
    virtual QString Name() const override; \
    virtual QString id() const override; \
    virtual QString Description() const override; \
  };

KLIP_EFFECT(KlipGlowEffect)
KLIP_EFFECT(KlipSharpenEffect)
KLIP_EFFECT(KlipVignetteEffect)
KLIP_EFFECT(KlipFilmGrainEffect)
KLIP_EFFECT(KlipVhsEffect)
KLIP_EFFECT(KlipLetterboxEffect)
KLIP_EFFECT(KlipColorAdjustEffect)
KLIP_EFFECT(KlipChromaticAberrationEffect)
KLIP_EFFECT(KlipLensDistortionEffect)
KLIP_EFFECT(KlipCameraShakeEffect)
KLIP_EFFECT(KlipStMapEffect)

#undef KLIP_EFFECT

}

#endif // KLIPEFFECTS_H

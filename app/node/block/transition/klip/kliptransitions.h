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

#ifndef KLIPTRANSITIONS_H
#define KLIPTRANSITIONS_H

#include "node/block/transition/transition.h"

namespace olive {

/**
 * @brief Base for KLIP's shader transitions: one GLSL file in :/shaders plus a few parameters.
 *
 * Every parameter added with AddParam() is passed to the shader as a uniform of the same name.
 * Audio gets a plain crossfade.
 */
class KlipTransition : public TransitionBlock
{
  Q_OBJECT
public:
  virtual QVector<CategoryID> Category() const override { return {kCategoryTransition}; }
  virtual ShaderCode GetShaderCode(const ShaderRequest &request) const override;
  virtual void Retranslate() override;

protected:
  explicit KlipTransition(const QString &shader) : shader_(shader) {}

  void AddParam(const QString &id, NodeValue::Type type, const QVariant &def, const char *name,
                const QStringList &combo = {}, double min = qQNaN(), double max = qQNaN());

  virtual void ShaderJobEvent(const NodeValueRow &value, ShaderJob *job) const override;
  virtual void SampleJobEvent(const SampleBuffer &from_samples, const SampleBuffer &to_samples, SampleBuffer &out_samples, double time_in) const override;

private:
  struct Param { QString id; const char *name; QStringList combo; };
  QString shader_;
  QVector<Param> params_;
};

// No Q_OBJECT here: moc doesn't expand macros, and nothing needs per-class meta objects
// (tr() resolves to KlipTransition's translation context).
#define KLIP_TRANSITION(Class) \
  class Class : public KlipTransition \
  { \
  public: \
    Class(); \
    NODE_DEFAULT_FUNCTIONS(Class) \
    virtual QString Name() const override; \
    virtual QString id() const override; \
    virtual QString Description() const override; \
  };

KLIP_TRANSITION(KlipWipeTransition)
KLIP_TRANSITION(KlipSlideTransition)
KLIP_TRANSITION(KlipIrisTransition)
KLIP_TRANSITION(KlipClockWipeTransition)
KLIP_TRANSITION(KlipZoomTransition)
KLIP_TRANSITION(KlipBlurDissolveTransition)
KLIP_TRANSITION(KlipWhipPanTransition)
KLIP_TRANSITION(KlipGlitchTransition)
KLIP_TRANSITION(KlipSpinTransition)
KLIP_TRANSITION(KlipLightLeakTransition)
KLIP_TRANSITION(KlipLumaFadeTransition)

#undef KLIP_TRANSITION

}

#endif // KLIPTRANSITIONS_H

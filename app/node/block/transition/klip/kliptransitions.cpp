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

#include "kliptransitions.h"

namespace olive {

#define super TransitionBlock

//
// Shared base
//

ShaderCode KlipTransition::GetShaderCode(const ShaderRequest &request) const
{
  Q_UNUSED(request)
  return ShaderCode(FileFunctions::ReadFileAsString(QStringLiteral(":/shaders/%1.frag").arg(shader_)), QString());
}

void KlipTransition::AddParam(const QString &id, NodeValue::Type type, const QVariant &def, const char *name,
                              const QStringList &combo, double min, double max)
{
  bool discrete = (type == NodeValue::kCombo || type == NodeValue::kBoolean);
  AddInput(id, type, def, discrete ? InputFlags(kInputFlagNotConnectable | kInputFlagNotKeyframable)
                                   : InputFlags(kInputFlagNotConnectable));
  if (!qIsNaN(min)) {
    SetInputProperty(id, QStringLiteral("min"), min);
  }
  if (!qIsNaN(max)) {
    SetInputProperty(id, QStringLiteral("max"), max);
  }
  params_.append({id, name, combo});
}

void KlipTransition::Retranslate()
{
  super::Retranslate();

  for (const Param &p : params_) {
    SetInputName(p.id, tr(p.name));
    if (!p.combo.isEmpty()) {
      QStringList translated;
      for (const QString &s : p.combo) {
        translated.append(tr(s.toUtf8().constData()));
      }
      SetComboBoxStrings(p.id, translated);
    }
  }
}

void KlipTransition::ShaderJobEvent(const NodeValueRow &value, ShaderJob *job) const
{
  for (const Param &p : params_) {
    job->Insert(p.id, value);
  }
}

void KlipTransition::SampleJobEvent(const SampleBuffer &from_samples, const SampleBuffer &to_samples, SampleBuffer &out_samples, double time_in) const
{
  // Audio: same crossfade as Cross Dissolve
  for (size_t i=0; i<out_samples.sample_count(); i++) {
    double progress = GetTotalProgress(out_samples.audio_params().samples_to_time(i).toDouble() + time_in);

    for (int j=0; j<out_samples.audio_params().channel_count(); j++) {
      out_samples.data(j)[i] = 0;

      if (from_samples.is_allocated() && i < from_samples.sample_count()) {
        out_samples.data(j)[i] += from_samples.data(j)[i] * TransformCurve(1.0 - progress);
      }

      if (to_samples.is_allocated()) {
        size_t remain = (out_samples.sample_count() - to_samples.sample_count());
        if (i >= remain) {
          out_samples.data(j)[i] += to_samples.data(j)[i - remain] * TransformCurve(progress);
        }
      }
    }
  }
}

//
// Transitions
//

static const QStringList kDirections = {"Left", "Right", "Up", "Down"};

#define KLIP_TRANSITION_INFO(Class, idname, name, desc) \
  QString Class::Name() const { return tr(name); } \
  QString Class::id() const { return QStringLiteral("com.klipvideoeditor.transition." idname); } \
  QString Class::Description() const { return tr(desc); }

KLIP_TRANSITION_INFO(KlipWipeTransition, "wipe", "Wipe", "Wipes from one clip to the next along any angle.")
KlipWipeTransition::KlipWipeTransition() : KlipTransition("klip_wipe")
{
  AddParam("angle_in", NodeValue::kFloat, 0.0, "Angle");
  AddParam("softness_in", NodeValue::kFloat, 0.1, "Softness", {}, 0.0, 1.0);
}

KLIP_TRANSITION_INFO(KlipSlideTransition, "slide", "Slide", "Pushes or slides the clips across the frame.")
KlipSlideTransition::KlipSlideTransition() : KlipTransition("klip_slide")
{
  AddParam("direction_in", NodeValue::kCombo, 0, "Direction", kDirections);
  AddParam("mode_in", NodeValue::kCombo, 0, "Mode", {"Push", "Slide In", "Slide Out"});
}

KLIP_TRANSITION_INFO(KlipIrisTransition, "iris", "Iris", "Opens or closes a shape to reveal the next clip.")
KlipIrisTransition::KlipIrisTransition() : KlipTransition("klip_iris")
{
  AddParam("shape_in", NodeValue::kCombo, 0, "Shape", {"Circle", "Diamond", "Square"});
  AddParam("softness_in", NodeValue::kFloat, 0.05, "Softness", {}, 0.0, 1.0);
  AddParam("close_in", NodeValue::kBoolean, false, "Close Instead of Open");
}

KLIP_TRANSITION_INFO(KlipClockWipeTransition, "clockwipe", "Clock Wipe", "Sweeps around the center like a clock hand.")
KlipClockWipeTransition::KlipClockWipeTransition() : KlipTransition("klip_clockwipe")
{
  AddParam("softness_in", NodeValue::kFloat, 0.02, "Softness", {}, 0.0, 0.5);
  AddParam("counterclockwise_in", NodeValue::kBoolean, false, "Counter-Clockwise");
}

KLIP_TRANSITION_INFO(KlipZoomTransition, "zoom", "Zoom", "Zooms through into the next clip with motion blur.")
KlipZoomTransition::KlipZoomTransition() : KlipTransition("klip_zoom")
{
  AddParam("mode_in", NodeValue::kCombo, 0, "Mode", {"Zoom In", "Zoom Out"});
  AddParam("strength_in", NodeValue::kFloat, 2.0, "Strength", {}, 1.0, 10.0);
}

KLIP_TRANSITION_INFO(KlipBlurDissolveTransition, "blurdissolve", "Blur Dissolve", "Blurs out of one clip and into the next.")
KlipBlurDissolveTransition::KlipBlurDissolveTransition() : KlipTransition("klip_blurdissolve")
{
  AddParam("amount_in", NodeValue::kFloat, 40.0, "Blur Amount", {}, 0.0, 400.0);
}

KLIP_TRANSITION_INFO(KlipWhipPanTransition, "whippan", "Whip Pan", "A fast motion-blurred pan into the next clip.")
KlipWhipPanTransition::KlipWhipPanTransition() : KlipTransition("klip_whippan")
{
  AddParam("direction_in", NodeValue::kCombo, 0, "Direction", kDirections);
  AddParam("blur_in", NodeValue::kFloat, 1.0, "Motion Blur", {}, 0.0, 3.0);
}

KLIP_TRANSITION_INFO(KlipGlitchTransition, "glitch", "Glitch", "Digital glitch: block shifts, RGB split and flicker.")
KlipGlitchTransition::KlipGlitchTransition() : KlipTransition("klip_glitch")
{
  AddParam("intensity_in", NodeValue::kFloat, 0.6, "Intensity", {}, 0.0, 1.0);
}

KLIP_TRANSITION_INFO(KlipSpinTransition, "spin", "Spin", "Spins out of one clip and into the next.")
KlipSpinTransition::KlipSpinTransition() : KlipTransition("klip_spin")
{
  AddParam("turns_in", NodeValue::kFloat, 1.0, "Turns", {}, 0.0, 10.0);
  AddParam("counterclockwise_in", NodeValue::kBoolean, false, "Counter-Clockwise");
}

KLIP_TRANSITION_INFO(KlipLightLeakTransition, "lightleak", "Light Leak", "A warm burst of light washes over the cut.")
KlipLightLeakTransition::KlipLightLeakTransition() : KlipTransition("klip_lightleak")
{
  AddParam("color_in", NodeValue::kColor, QVariant::fromValue(Color(1.0, 0.72, 0.4)), "Color");
  AddParam("intensity_in", NodeValue::kFloat, 1.0, "Intensity", {}, 0.0, 3.0);
}

KLIP_TRANSITION_INFO(KlipLumaFadeTransition, "lumafade", "Luma Fade", "Dissolves through the brightness of the outgoing clip.")
KlipLumaFadeTransition::KlipLumaFadeTransition() : KlipTransition("klip_lumafade")
{
  AddParam("softness_in", NodeValue::kFloat, 0.15, "Softness", {}, 0.0, 1.0);
  AddParam("invert_in", NodeValue::kBoolean, false, "Bright Areas First");
}

}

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

#include "klipeffects.h"

namespace olive {

#define super Node

const QString KlipEffect::kTextureInput = QStringLiteral("tex_in");

//
// Shared base
//

KlipEffect::KlipEffect(const QString &shader, CategoryID category) :
  shader_(shader),
  category_(category)
{
  AddInput(kTextureInput, NodeValue::kTexture, InputFlags(kInputFlagNotKeyframable));
  SetFlag(kVideoEffect);
  SetEffectInput(kTextureInput);
}

void KlipEffect::AddParam(const QString &id, NodeValue::Type type, const QVariant &def, const char *name,
                          const QStringList &combo, double min, double max)
{
  if (type == NodeValue::kTexture) {
    AddInput(id, type, InputFlags(kInputFlagNotKeyframable));
  } else if (type == NodeValue::kCombo || type == NodeValue::kBoolean) {
    AddInput(id, type, def, InputFlags(kInputFlagNotConnectable | kInputFlagNotKeyframable));
  } else {
    AddInput(id, type, def);
  }
  if (!qIsNaN(min)) {
    SetInputProperty(id, QStringLiteral("min"), min);
  }
  if (!qIsNaN(max)) {
    SetInputProperty(id, QStringLiteral("max"), max);
  }
  params_.append({id, name, combo});
}

void KlipEffect::Retranslate()
{
  super::Retranslate();

  SetInputName(kTextureInput, tr("Texture"));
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

void KlipEffect::Value(const NodeValueRow &value, const NodeGlobals &globals, NodeValueTable *table) const
{
  TexturePtr tex = value[kTextureInput].toTexture();
  if (!tex) {
    return;
  }

  ShaderJob job(value);
  job.Insert(QStringLiteral("resolution_in"), NodeValue(NodeValue::kVec2, tex->virtual_resolution(), this));
  job.Insert(QStringLiteral("time_in"), NodeValue(NodeValue::kFloat, globals.time().in().toDouble(), this));
  table->Push(NodeValue::kTexture, tex->toJob(job), this);
}

ShaderCode KlipEffect::GetShaderCode(const ShaderRequest &request) const
{
  Q_UNUSED(request)
  return ShaderCode(FileFunctions::ReadFileAsString(QStringLiteral(":/shaders/%1.frag").arg(shader_)));
}

//
// Effects
//

#define KLIP_EFFECT_INFO(Class, idname, name, desc) \
  QString Class::Name() const { return tr(name); } \
  QString Class::id() const { return QStringLiteral("com.klipvideoeditor.effect." idname); } \
  QString Class::Description() const { return tr(desc); }

KLIP_EFFECT_INFO(KlipGlowEffect, "glow", "Glow", "Makes bright areas bloom with a soft glow.")
KlipGlowEffect::KlipGlowEffect() : KlipEffect("klip_glow", kCategoryFilter)
{
  AddParam("threshold_in", NodeValue::kFloat, 0.7, "Threshold", {}, 0.0, 1.0);
  AddParam("intensity_in", NodeValue::kFloat, 1.0, "Intensity", {}, 0.0, 10.0);
  AddParam("radius_in", NodeValue::kFloat, 30.0, "Radius", {}, 0.0, 500.0);
  AddParam("tint_in", NodeValue::kColor, QVariant::fromValue(Color(1.0, 1.0, 1.0)), "Tint");
}

KLIP_EFFECT_INFO(KlipSharpenEffect, "sharpen", "Sharpen", "Sharpens detail with an unsharp mask.")
KlipSharpenEffect::KlipSharpenEffect() : KlipEffect("klip_sharpen", kCategoryFilter)
{
  AddParam("amount_in", NodeValue::kFloat, 1.0, "Amount", {}, 0.0, 10.0);
  AddParam("radius_in", NodeValue::kFloat, 1.5, "Radius", {}, 0.5, 20.0);
}

KLIP_EFFECT_INFO(KlipVignetteEffect, "vignette", "Vignette", "Darkens (or tints) the edges of the frame.")
KlipVignetteEffect::KlipVignetteEffect() : KlipEffect("klip_vignette", kCategoryFilter)
{
  AddParam("amount_in", NodeValue::kFloat, 0.5, "Amount", {}, 0.0, 1.0);
  AddParam("size_in", NodeValue::kFloat, 0.6, "Size", {}, 0.0, 1.5);
  AddParam("softness_in", NodeValue::kFloat, 0.5, "Softness", {}, 0.01, 1.5);
  AddParam("circular_in", NodeValue::kBoolean, true, "Circular");
  AddParam("color_in", NodeValue::kColor, QVariant::fromValue(Color(0.0, 0.0, 0.0)), "Color");
}

KLIP_EFFECT_INFO(KlipFilmGrainEffect, "filmgrain", "Film Grain", "Adds animated film grain.")
KlipFilmGrainEffect::KlipFilmGrainEffect() : KlipEffect("klip_filmgrain", kCategoryFilter)
{
  AddParam("amount_in", NodeValue::kFloat, 0.12, "Amount", {}, 0.0, 1.0);
  AddParam("size_in", NodeValue::kFloat, 1.5, "Grain Size", {}, 1.0, 10.0);
  AddParam("colored_in", NodeValue::kBoolean, false, "Colored Grain");
}

KLIP_EFFECT_INFO(KlipVhsEffect, "vhs", "VHS", "Retro tape look: wobble, color bleed, scanlines and noise.")
KlipVhsEffect::KlipVhsEffect() : KlipEffect("klip_vhs", kCategoryFilter)
{
  AddParam("amount_in", NodeValue::kFloat, 0.7, "Amount", {}, 0.0, 1.0);
}

KLIP_EFFECT_INFO(KlipLetterboxEffect, "letterbox", "Letterbox", "Adds cinematic bars for a wider (or taller) aspect ratio.")
KlipLetterboxEffect::KlipLetterboxEffect() : KlipEffect("klip_letterbox", kCategoryFilter)
{
  AddParam("aspect_in", NodeValue::kFloat, 2.39, "Aspect Ratio", {}, 0.1, 10.0);
  AddParam("color_in", NodeValue::kColor, QVariant::fromValue(Color(0.0, 0.0, 0.0)), "Bar Color");
}

KLIP_EFFECT_INFO(KlipColorAdjustEffect, "coloradjust", "Color Adjust", "Exposure, contrast, saturation, white balance and gamma in one place.")
KlipColorAdjustEffect::KlipColorAdjustEffect() : KlipEffect("klip_coloradjust", kCategoryColor)
{
  AddParam("exposure_in", NodeValue::kFloat, 0.0, "Exposure", {}, -10.0, 10.0);
  AddParam("contrast_in", NodeValue::kFloat, 1.0, "Contrast", {}, 0.0, 4.0);
  AddParam("saturation_in", NodeValue::kFloat, 1.0, "Saturation", {}, 0.0, 4.0);
  AddParam("temperature_in", NodeValue::kFloat, 0.0, "Temperature", {}, -1.0, 1.0);
  AddParam("tint_in", NodeValue::kFloat, 0.0, "Tint", {}, -1.0, 1.0);
  AddParam("gamma_in", NodeValue::kFloat, 1.0, "Gamma", {}, 0.1, 5.0);
}

KLIP_EFFECT_INFO(KlipChromaticAberrationEffect, "chromaticaberration", "Chromatic Aberration", "Splits red and blue like a cheap lens.")
KlipChromaticAberrationEffect::KlipChromaticAberrationEffect() : KlipEffect("klip_chromatic", kCategoryDistort)
{
  AddParam("amount_in", NodeValue::kFloat, 6.0, "Amount", {}, 0.0, 200.0);
  AddParam("mode_in", NodeValue::kCombo, 0, "Mode", {"Radial", "Horizontal"});
}

KLIP_EFFECT_INFO(KlipLensDistortionEffect, "lensdistortion", "Lens Distortion", "Barrel or pincushion lens distortion.")
KlipLensDistortionEffect::KlipLensDistortionEffect() : KlipEffect("klip_lensdistort", kCategoryDistort)
{
  AddParam("amount_in", NodeValue::kFloat, 0.2, "Distortion", {}, -1.0, 1.0);
  AddParam("secondary_in", NodeValue::kFloat, 0.0, "Secondary", {}, -1.0, 1.0);
  AddParam("zoom_in", NodeValue::kFloat, 1.0, "Zoom", {}, 0.1, 5.0);
  AddParam("fill_in", NodeValue::kBoolean, true, "Auto Zoom to Fill");
}

KLIP_EFFECT_INFO(KlipCameraShakeEffect, "camerashake", "Camera Shake", "Adds a smooth, handheld-style camera shake.")
KlipCameraShakeEffect::KlipCameraShakeEffect() : KlipEffect("klip_camerashake", kCategoryDistort)
{
  AddParam("amplitude_in", NodeValue::kFloat, 20.0, "Amplitude", {}, 0.0, 1000.0);
  AddParam("frequency_in", NodeValue::kFloat, 3.0, "Frequency", {}, 0.0, 60.0);
  AddParam("rotation_in", NodeValue::kFloat, 1.0, "Rotation", {}, 0.0, 45.0);
  AddParam("zoom_in", NodeValue::kFloat, 1.05, "Zoom", {}, 1.0, 3.0);
  AddParam("seed_in", NodeValue::kFloat, 1.0, "Seed");
}

KLIP_EFFECT_INFO(KlipStMapEffect, "stmap", "ST Map", "Remaps the image with an ST map, such as a lens undistort/redistort EXR.")
KlipStMapEffect::KlipStMapEffect() : KlipEffect("klip_stmap", kCategoryDistort)
{
  AddParam("map_in", NodeValue::kTexture, QVariant(), "ST Map");
  AddParam("bottom_origin_in", NodeValue::kBoolean, true, "Origin at Bottom-Left (Nuke)");
}

}

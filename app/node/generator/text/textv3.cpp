/***

  Olive - Non-Linear Video Editor
  Copyright (C) 2022 Olive Team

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

#include "textv3.h"

#include <QAbstractTextDocumentLayout>
#include <QDateTime>
#include <QLinearGradient>
#include <QPainter>
#include <QTextBlock>
#include <QTextDocument>
#include <QTextLayout>
#include <QtMath>
#include <algorithm>
#include <cmath>
#include <vector>

#include "common/html.h"
#include "core.h"
#include "node/project.h"
#include "node/nodeundo.h"

namespace olive {

#define super ShapeNodeBase

enum TextVerticalAlign {
  kVerticalAlignTop,
  kVerticalAlignCenter,
  kVerticalAlignBottom,
};

const QString TextGeneratorV3::kTextInput = QStringLiteral("text_in");
const QString TextGeneratorV3::kVerticalAlignmentInput = QStringLiteral("valign_in");
const QString TextGeneratorV3::kUseArgsInput = QStringLiteral("use_args_in");
const QString TextGeneratorV3::kArgsInput = QStringLiteral("args_in");

const QString TextGeneratorV3::kOutlineWidthInput = QStringLiteral("klip_outline_width_in");
const QString TextGeneratorV3::kOutlineColorInput = QStringLiteral("klip_outline_color_in");
const QString TextGeneratorV3::kShadowOpacityInput = QStringLiteral("klip_shadow_opacity_in");
const QString TextGeneratorV3::kShadowColorInput = QStringLiteral("klip_shadow_color_in");
const QString TextGeneratorV3::kShadowDistanceInput = QStringLiteral("klip_shadow_distance_in");
const QString TextGeneratorV3::kShadowAngleInput = QStringLiteral("klip_shadow_angle_in");
const QString TextGeneratorV3::kShadowBlurInput = QStringLiteral("klip_shadow_blur_in");
const QString TextGeneratorV3::kGradientInput = QStringLiteral("klip_gradient_in");
const QString TextGeneratorV3::kGradientTopInput = QStringLiteral("klip_gradient_top_in");
const QString TextGeneratorV3::kGradientBottomInput = QStringLiteral("klip_gradient_bottom_in");
const QString TextGeneratorV3::kBoxInput = QStringLiteral("klip_box_in");
const QString TextGeneratorV3::kBoxColorInput = QStringLiteral("klip_box_color_in");
const QString TextGeneratorV3::kBoxPaddingInput = QStringLiteral("klip_box_padding_in");
const QString TextGeneratorV3::kBoxRadiusInput = QStringLiteral("klip_box_radius_in");
const QString TextGeneratorV3::kInAnimInput = QStringLiteral("klip_in_anim_in");
const QString TextGeneratorV3::kInDurationInput = QStringLiteral("klip_in_duration_in");
const QString TextGeneratorV3::kOutAnimInput = QStringLiteral("klip_out_anim_in");
const QString TextGeneratorV3::kOutStartInput = QStringLiteral("klip_out_start_in");
const QString TextGeneratorV3::kOutDurationInput = QStringLiteral("klip_out_duration_in");

static const QString kKlipTimeInput = QStringLiteral("klip_time_in");

TextGeneratorV3::TextGeneratorV3() :
  ShapeNodeBase(false),
  dont_emit_valign_(false)
{
  AddInput(kTextInput, NodeValue::kText, QStringLiteral("<p style='font-size: 72pt; color: white;'>%1</p>").arg(tr("Sample Text")));
  SetInputProperty(kTextInput, QStringLiteral("vieweronly"), true);

  SetStandardValue(kSizeInput, QVector2D(400, 300));

  AddInput(kVerticalAlignmentInput, NodeValue::kCombo, InputFlags(kInputFlagHidden | kInputFlagStatic));

  AddInput(kUseArgsInput, NodeValue::kBoolean, true, InputFlags(kInputFlagHidden | kInputFlagStatic));

  AddInput(kArgsInput, NodeValue::kText, InputFlags(kInputFlagArray));
  SetInputProperty(kArgsInput, QStringLiteral("arraystart"), 1);

  // KLIP styling and animation, all off by default
  const InputFlags discrete(kInputFlagNotConnectable | kInputFlagNotKeyframable);
  AddInput(kOutlineWidthInput, NodeValue::kFloat, 0.0);
  SetInputProperty(kOutlineWidthInput, QStringLiteral("min"), 0.0);
  AddInput(kOutlineColorInput, NodeValue::kColor, QVariant::fromValue(Color(0.0, 0.0, 0.0)));
  AddInput(kShadowOpacityInput, NodeValue::kFloat, 0.0);
  SetInputProperty(kShadowOpacityInput, QStringLiteral("min"), 0.0);
  SetInputProperty(kShadowOpacityInput, QStringLiteral("max"), 1.0);
  AddInput(kShadowColorInput, NodeValue::kColor, QVariant::fromValue(Color(0.0, 0.0, 0.0)));
  AddInput(kShadowDistanceInput, NodeValue::kFloat, 8.0);
  AddInput(kShadowAngleInput, NodeValue::kFloat, 45.0);
  AddInput(kShadowBlurInput, NodeValue::kFloat, 8.0);
  SetInputProperty(kShadowBlurInput, QStringLiteral("min"), 0.0);
  AddInput(kGradientInput, NodeValue::kBoolean, false, discrete);
  AddInput(kGradientTopInput, NodeValue::kColor, QVariant::fromValue(Color(1.0, 0.85, 0.3)));
  AddInput(kGradientBottomInput, NodeValue::kColor, QVariant::fromValue(Color(1.0, 0.25, 0.4)));
  AddInput(kBoxInput, NodeValue::kBoolean, false, discrete);
  AddInput(kBoxColorInput, NodeValue::kColor, QVariant::fromValue(Color(0.0, 0.0, 0.0, 0.6)));
  AddInput(kBoxPaddingInput, NodeValue::kFloat, 24.0);
  SetInputProperty(kBoxPaddingInput, QStringLiteral("min"), 0.0);
  AddInput(kBoxRadiusInput, NodeValue::kFloat, 12.0);
  SetInputProperty(kBoxRadiusInput, QStringLiteral("min"), 0.0);
  AddInput(kInAnimInput, NodeValue::kCombo, int(kAnimNone), discrete);
  AddInput(kInDurationInput, NodeValue::kFloat, 1.0, discrete);
  SetInputProperty(kInDurationInput, QStringLiteral("min"), 0.01);
  AddInput(kOutAnimInput, NodeValue::kCombo, int(kAnimNone), discrete);
  AddInput(kOutStartInput, NodeValue::kFloat, 4.0, discrete);
  SetInputProperty(kOutStartInput, QStringLiteral("min"), 0.0);
  AddInput(kOutDurationInput, NodeValue::kFloat, 1.0, discrete);
  SetInputProperty(kOutDurationInput, QStringLiteral("min"), 0.01);

  text_gizmo_ = new TextGizmo(this);
  text_gizmo_->SetInput(NodeInput(this, kTextInput));
  connect(text_gizmo_, &TextGizmo::Activated, this, &TextGeneratorV3::GizmoActivated);
  connect(text_gizmo_, &TextGizmo::Deactivated, this, &TextGeneratorV3::GizmoDeactivated);
}

QString TextGeneratorV3::Name() const
{
  return tr("Text");
}

QString TextGeneratorV3::id() const
{
  return QStringLiteral("org.olivevideoeditor.Olive.text3");
}

QVector<Node::CategoryID> TextGeneratorV3::Category() const
{
  return {kCategoryGenerator};
}

QString TextGeneratorV3::Description() const
{
  return tr("Generate rich text.");
}

void TextGeneratorV3::Retranslate()
{
  super::Retranslate();

  SetInputName(kTextInput, tr("Text"));
  SetInputName(kVerticalAlignmentInput, tr("Vertical Alignment"));
  SetComboBoxStrings(kVerticalAlignmentInput, {tr("Top"), tr("Middle"), tr("Bottom")});
  SetInputName(kArgsInput, tr("Arguments"));

  SetInputName(kOutlineWidthInput, tr("Outline Width"));
  SetInputName(kOutlineColorInput, tr("Outline Color"));
  SetInputName(kShadowOpacityInput, tr("Shadow Opacity"));
  SetInputName(kShadowColorInput, tr("Shadow Color"));
  SetInputName(kShadowDistanceInput, tr("Shadow Distance"));
  SetInputName(kShadowAngleInput, tr("Shadow Angle"));
  SetInputName(kShadowBlurInput, tr("Shadow Blur"));
  SetInputName(kGradientInput, tr("Gradient Fill"));
  SetInputName(kGradientTopInput, tr("Gradient Top"));
  SetInputName(kGradientBottomInput, tr("Gradient Bottom"));
  SetInputName(kBoxInput, tr("Background Box"));
  SetInputName(kBoxColorInput, tr("Box Color"));
  SetInputName(kBoxPaddingInput, tr("Box Padding"));
  SetInputName(kBoxRadiusInput, tr("Box Corner Radius"));

  const QStringList anims = {tr("None"), tr("Fade"), tr("Slide Up"), tr("Zoom"), tr("Wipe"), tr("Typewriter"),
                             tr("Letters Fade"), tr("Letters Slide Up"), tr("Letters Pop")};
  SetInputName(kInAnimInput, tr("In Animation"));
  SetComboBoxStrings(kInAnimInput, anims);
  SetInputName(kInDurationInput, tr("In Duration (s)"));
  SetInputName(kOutAnimInput, tr("Out Animation"));
  SetComboBoxStrings(kOutAnimInput, anims);
  SetInputName(kOutStartInput, tr("Out Starts At (s)"));
  SetInputName(kOutDurationInput, tr("Out Duration (s)"));
}

void TextGeneratorV3::Value(const NodeValueRow &value, const NodeGlobals &globals, NodeValueTable *table) const
{
  QString text = value[kTextInput].toString();

  if (value[kUseArgsInput].toBool()) {
    auto args = value[kArgsInput].toArray();
    if (!args.empty()) {
      QStringList list;
      list.reserve(args.size());
      for (size_t i=0; i<args.size(); i++) {
        list.append(args[i].toString());
      }

      text = FormatString(text, list);
    }
  }

  if (!text.isEmpty()) {
    TexturePtr base = value[kTextInput].toTexture();

    VideoParams text_params = base ? base->params() : globals.vparams();
    text_params.set_format(PixelFormat::U8);
    text_params.set_colorspace(project()->color_manager()->GetDefaultInputColorSpace());

    GenerateJob job(value);
    job.Insert(kTextInput, NodeValue(NodeValue::kText, text));

    // Only animated text depends on time; static text keeps rendering once
    if (value[kInAnimInput].toInt() != kAnimNone || value[kOutAnimInput].toInt() != kAnimNone) {
      job.Insert(kKlipTimeInput, NodeValue(NodeValue::kFloat, globals.time().in().toDouble(), this));
    }

    PushMergableJob(value, Texture::Job(text_params, job), table);
  } else if (value[kBaseInput].toTexture()) {
    table->Push(value[kBaseInput]);
  }
}

namespace {

constexpr double kPi = 3.14159265358979323846;

// KLIP color inputs are scene-linear; the text layer is tagged as the default (sRGB) input space
QColor ToSrgb(const Color &c)
{
  auto enc = [](double v) {
    v = std::clamp(v, 0.0, 1.0);
    return v <= 0.0031308 ? v * 12.92 : 1.055 * std::pow(v, 1.0 / 2.4) - 0.055;
  };
  return QColor::fromRgbF(enc(c.red()), enc(c.green()), enc(c.blue()), std::clamp(double(c.alpha()), 0.0, 1.0));
}

double EaseOut(double t)
{
  t = std::clamp(t, 0.0, 1.0);
  return 1.0 - std::pow(1.0 - t, 3.0);
}

double EaseOutBack(double t)
{
  t = std::clamp(t, 0.0, 1.0);
  const double c1 = 1.70158, c3 = c1 + 1.0;
  return 1.0 + c3 * std::pow(t - 1.0, 3.0) + c1 * std::pow(t - 1.0, 2.0);
}

// Same coverage as `src`, every pixel painted `color`
QImage Tinted(const QImage &src, const QColor &color)
{
  QImage out(src.size(), QImage::Format_ARGB32_Premultiplied);
  out.fill(Qt::transparent);
  QPainter p(&out);
  p.drawImage(0, 0, src);
  p.setCompositionMode(QPainter::CompositionMode_SourceIn);
  p.fillRect(out.rect(), color);
  return out;
}

// One running-sum box blur pass over premultiplied ARGB32, along rows or columns
void BoxBlurPass(QImage &img, int r, bool horizontal)
{
  const int w = img.width(), h = img.height();
  const int n = horizontal ? w : h, lines = horizontal ? h : w;
  const int win = 2 * r + 1;
  uchar *bits = img.bits();
  const qsizetype bpl = img.bytesPerLine();
  auto at = [&](int line, int i) -> uint32_t & {
    return horizontal ? reinterpret_cast<uint32_t *>(bits + line * bpl)[i]
                      : reinterpret_cast<uint32_t *>(bits + i * bpl)[line];
  };

  std::vector<uint32_t> buf(n);
  for (int l = 0; l < lines; l++) {
    for (int i = 0; i < n; i++) {
      buf[i] = at(l, i);
    }
    auto ch = [&](int i, int c) { return int((buf[std::clamp(i, 0, n - 1)] >> (c * 8)) & 0xFF); };
    int sum[4] = {0, 0, 0, 0};
    for (int c = 0; c < 4; c++) {
      for (int k = -r; k <= r; k++) {
        sum[c] += ch(k, c);
      }
    }
    for (int i = 0; i < n; i++) {
      uint32_t px = 0;
      for (int c = 0; c < 4; c++) {
        px |= uint32_t(sum[c] / win) << (c * 8);
        sum[c] += ch(i + r + 1, c) - ch(i - r, c);
      }
      at(l, i) = px;
    }
  }
}

// Three box passes each way approximate a Gaussian of about this radius
void Blur(QImage &img, double radius)
{
  int r = qRound(radius / 2.0);
  if (r < 1) {
    return;
  }
  for (int i = 0; i < 3; i++) {
    BoxBlurPass(img, r, true);
    BoxBlurPass(img, r, false);
  }
}

struct Letter
{
  QRectF rect;
  int index;
};

// Every visible character with its cell in document coordinates
QVector<Letter> FindLetters(QTextDocument &doc)
{
  QVector<Letter> letters;
  int index = 0;
  for (QTextBlock b = doc.begin(); b.isValid(); b = b.next()) {
    QTextLayout *layout = b.layout();
    const QPointF origin = doc.documentLayout()->blockBoundingRect(b).topLeft();
    const QString text = b.text();
    for (int li = 0; li < layout->lineCount(); li++) {
      QTextLine line = layout->lineAt(li);
      const int end = std::min(line.textStart() + line.textLength(), int(text.size()));
      for (int i = line.textStart(); i < end; i++) {
        if (text.at(i).isSpace() || text.at(i).isLowSurrogate()) {
          continue;
        }
        const int next = text.at(i).isHighSurrogate() ? i + 2 : i + 1;
        const qreal x1 = line.cursorToX(i), x2 = line.cursorToX(next);
        // Generous vertical room so ascenders, descenders and accents aren't cut off
        QRectF cell(std::min(x1, x2), line.y() - line.height() * 0.25, std::abs(x2 - x1), line.height() * 1.5);
        letters.append({cell.translated(origin), index++});
      }
    }
  }
  return letters;
}

// Tight bounds of the laid-out text in document coordinates
QRectF TextBounds(QTextDocument &doc)
{
  QRectF bounds;
  for (QTextBlock b = doc.begin(); b.isValid(); b = b.next()) {
    QTextLayout *layout = b.layout();
    const QPointF origin = doc.documentLayout()->blockBoundingRect(b).topLeft();
    for (int li = 0; li < layout->lineCount(); li++) {
      bounds |= layout->lineAt(li).naturalTextRect().translated(origin);
    }
  }
  return bounds;
}

bool IsPerLetter(int anim)
{
  return anim >= TextGeneratorV3::kAnimTypewriter;
}

}

void TextGeneratorV3::GenerateFrame(FramePtr frame, const GenerateJob& job) const
{
  QImage img(reinterpret_cast<uchar*>(frame->data()), frame->width(), frame->height(), frame->linesize_bytes(), QImage::Format_RGBA8888_Premultiplied);
  img.fill(Qt::transparent);

  // 96 DPI in DPM (96 / 2.54 * 100)
  const int dpm = 3780;
  img.setDotsPerMeterX(dpm);
  img.setDotsPerMeterY(dpm);

  QTextDocument text_doc;
  text_doc.documentLayout()->setPaintDevice(&img);

  QString html = job.Get(kTextInput).toString();
  Html::HtmlToDoc(&text_doc, html);

  QVector2D size = job.Get(kSizeInput).toVec2();
  text_doc.setTextWidth(size.x());

  // Document -> frame transform (as before: divider, position, center, then vertical alignment)
  const double divider = frame->video_params().divider();
  QVector2D pos = job.Get(kPositionInput).toVec2();
  QTransform box_xf;
  box_xf.scale(1.0 / divider, 1.0 / divider);
  box_xf.translate(pos.x() - size.x()/2, pos.y() - size.y()/2);
  box_xf.translate(frame->video_params().width()/2, frame->video_params().height()/2);

  double valign = 0;
  switch (static_cast<VerticalAlignment>(job.Get(kVerticalAlignmentInput).toInt())) {
  case kVAlignTop:
    break;
  case kVAlignMiddle:
    valign = size.y()/2-text_doc.size().height()/2;
    break;
  case kVAlignBottom:
    valign = size.y()-text_doc.size().height();
    break;
  }
  const QTransform doc_xf = QTransform::fromTranslate(0, valign) * box_xf;

  // Ensure default text color is white
  QAbstractTextDocumentLayout::PaintContext ctx;
  ctx.palette.setColor(QPalette::Text, Qt::white);

  // Animation phase: the out animation takes over once its start time is reached
  const double t = job.Get(kKlipTimeInput).toDouble();
  int anim = job.Get(kInAnimInput).toInt();
  double progress = 1.0;
  bool outgoing = false;
  if (job.Get(kOutAnimInput).toInt() != kAnimNone && t >= job.Get(kOutStartInput).toDouble()) {
    anim = job.Get(kOutAnimInput).toInt();
    progress = 1.0 - std::clamp((t - job.Get(kOutStartInput).toDouble()) / std::max(job.Get(kOutDurationInput).toDouble(), 0.01), 0.0, 1.0);
    outgoing = true;
  } else if (anim != kAnimNone) {
    progress = std::clamp(t / std::max(job.Get(kInDurationInput).toDouble(), 0.01), 0.0, 1.0);
  }
  const double eased = EaseOut(progress);
  const double direction = outgoing ? -1.0 : 1.0;   // slide in from below, slide out upward

  const QRectF bounds = TextBounds(text_doc);

  // 1. Text layer, letter by letter when the animation asks for it
  QImage layer(img.size(), QImage::Format_ARGB32_Premultiplied);
  layer.fill(Qt::transparent);
  layer.setDotsPerMeterX(dpm);
  layer.setDotsPerMeterY(dpm);
  {
    QPainter tp(&layer);
    tp.setRenderHint(QPainter::Antialiasing);
    tp.setRenderHint(QPainter::TextAntialiasing);
    tp.setTransform(box_xf);
    tp.setClipRect(QRectF(0, 0, size.x(), size.y()));
    tp.translate(0, valign);

    if (IsPerLetter(anim) && progress < 1.0) {
      const QVector<Letter> letters = FindLetters(text_doc);
      const int n = letters.size();
      const double window = 0.5;   // each letter animates over half the duration, staggered
      for (const Letter &l : letters) {
        const double start = n > 1 ? double(l.index) / (n - 1) * (1.0 - window) : 0.0;
        const double lp = std::clamp((progress - start) / window, 0.0, 1.0);
        double alpha = EaseOut(lp), dy = 0, scale = 1.0;
        switch (anim) {
        case kAnimTypewriter:
          alpha = (progress * n > l.index) ? 1.0 : 0.0;
          break;
        case kAnimLettersSlideUp:
          dy = direction * (1.0 - EaseOut(lp)) * l.rect.height() * 0.4;
          break;
        case kAnimLettersPop:
          scale = 0.3 + 0.7 * EaseOutBack(lp);
          break;
        default:
          break;
        }
        if (alpha <= 0.0) {
          continue;
        }
        tp.save();
        tp.setOpacity(alpha);
        const QPointF c = l.rect.center();
        tp.translate(c);
        tp.scale(scale, scale);
        tp.translate(-c);
        tp.translate(0, dy);
        tp.setClipRect(l.rect, Qt::IntersectClip);
        text_doc.documentLayout()->draw(&tp, ctx);
        tp.restore();
      }
    } else {
      text_doc.documentLayout()->draw(&tp, ctx);
    }

    if (job.Get(kGradientInput).toBool() && !bounds.isEmpty()) {
      // Recolor the glyphs top to bottom, keeping their coverage
      QLinearGradient g(bounds.topLeft(), bounds.bottomLeft());
      g.setColorAt(0, ToSrgb(job.Get(kGradientTopInput).toColor()));
      g.setColorAt(1, ToSrgb(job.Get(kGradientBottomInput).toColor()));
      tp.setCompositionMode(QPainter::CompositionMode_SourceIn);
      tp.fillRect(QRectF(-size.x(), -size.y(), size.x() * 3, size.y() * 3), g);
    }
  }

  // 2. Composite onto the frame: box, shadow, outline, text, all moved by whole-text animations
  QPainter p(&img);
  p.setRenderHint(QPainter::Antialiasing);
  p.setRenderHint(QPainter::SmoothPixmapTransform);

  const QRectF bounds_px = doc_xf.mapRect(bounds);
  if (!IsPerLetter(anim) && progress < 1.0) {
    switch (anim) {
    case kAnimFade:
      p.setOpacity(eased);
      break;
    case kAnimSlideUp:
      p.setOpacity(eased);
      p.translate(0, direction * (1.0 - eased) * frame->video_params().height() / divider * 0.08);
      break;
    case kAnimZoom: {
      p.setOpacity(eased);
      const QPointF c = bounds_px.center();
      p.translate(c);
      p.scale(0.7 + 0.3 * eased, 0.7 + 0.3 * eased);
      p.translate(-c);
      break;
    }
    case kAnimWipe: {
      const double margin = 200.0 / divider;   // also reveals outline, shadow and box
      QRectF reveal = bounds_px.adjusted(-margin, -margin, margin, margin);
      reveal.setWidth(reveal.width() * eased);
      p.setClipRect(reveal);
      break;
    }
    default:
      break;
    }
  } else if (IsPerLetter(anim)) {
    // The box fades with the letters rather than popping in
    p.setOpacity(1.0);
  }

  if (job.Get(kBoxInput).toBool() && !bounds.isEmpty()) {
    const double pad = job.Get(kBoxPaddingInput).toDouble();
    const double radius = job.Get(kBoxRadiusInput).toDouble() / divider;
    p.save();
    if (IsPerLetter(anim) && progress < 1.0) {
      p.setOpacity(eased);
    }
    p.setPen(Qt::NoPen);
    p.setBrush(ToSrgb(job.Get(kBoxColorInput).toColor()));
    p.drawRoundedRect(doc_xf.mapRect(bounds.adjusted(-pad, -pad, pad, pad)), radius, radius);
    p.restore();
  }

  const double shadow_opacity = job.Get(kShadowOpacityInput).toDouble();
  if (shadow_opacity > 0.0) {
    QColor sc = ToSrgb(job.Get(kShadowColorInput).toColor());
    sc.setAlphaF(sc.alphaF() * std::min(shadow_opacity, 1.0));
    QImage shadow = Tinted(layer, sc);
    Blur(shadow, job.Get(kShadowBlurInput).toDouble() / divider);
    const double dist = job.Get(kShadowDistanceInput).toDouble() / divider;
    const double angle = qDegreesToRadians(job.Get(kShadowAngleInput).toDouble());
    p.drawImage(QPointF(std::cos(angle) * dist, std::sin(angle) * dist), shadow);
  }

  const double outline = job.Get(kOutlineWidthInput).toDouble() / divider;
  if (outline > 0.0) {
    // Stamp the glyph shape around two rings: a solid outline without needing glyph paths
    const QImage stamp = Tinted(layer, ToSrgb(job.Get(kOutlineColorInput).toColor()));
    for (double ring : {outline, outline * 0.5}) {
      const int steps = std::max(8, int(std::ceil(2.0 * kPi * ring / 1.5)));
      for (int i = 0; i < steps; i++) {
        const double a = 2.0 * kPi * i / steps;
        p.drawImage(QPointF(std::cos(a) * ring, std::sin(a) * ring), stamp);
      }
    }
  }

  p.drawImage(0, 0, layer);
}

void TextGeneratorV3::UpdateGizmoPositions(const NodeValueRow &row, const NodeGlobals &globals)
{
  super::UpdateGizmoPositions(row, globals);

  QRectF rect = poly_gizmo()->GetPolygon().boundingRect();
  text_gizmo_->SetRect(rect);
  text_gizmo_->SetHtml(row[kTextInput].toString());
}

Qt::Alignment TextGeneratorV3::GetQtAlignmentFromOurs(VerticalAlignment v)
{
  switch (v) {
  case kVAlignTop:
    return Qt::AlignTop;
  case kVAlignMiddle:
    return Qt::AlignVCenter;
  case kVAlignBottom:
    return Qt::AlignBottom;
  }
  return Qt::Alignment();
}

TextGeneratorV3::VerticalAlignment TextGeneratorV3::GetOurAlignmentFromQts(Qt::Alignment v)
{
  switch (v) {
  case Qt::AlignTop:
    return kVAlignTop;
  case Qt::AlignVCenter:
    return kVAlignMiddle;
  case Qt::AlignBottom:
    return kVAlignBottom;
  }

  return kVAlignTop;
}

QString TextGeneratorV3::FormatString(const QString &input, const QStringList &args)
{
  QString output;
  output.reserve(input.size());

  for (int i=0; i<input.size(); i++) {
    const QChar &this_char = input.at(i);

    if (i < input.size()-1 && this_char == '%') {
      const QChar &next_char = input.at(i+1);
      if (next_char == '%') {
        // Double percent, append a single percent
        output.append('%');
        i++;
      } else if (next_char.isDigit()) {
        // Find length of number
        QString num;
        i++;
        while (i < input.size() && input.at(i).isDigit()) {
          num.append(input.at(i));
          i++;
        }
        i--;
        int index = num.toInt()-1;
        if (index >= 0 && index < args.size()) {
          output.append(args.at(index));
        }
      } else {
        output.append(this_char);
      }
    } else {
      output.append(this_char);
    }
  }

  return output;
}

void TextGeneratorV3::InputValueChangedEvent(const QString &input, int element)
{
  if (input == kVerticalAlignmentInput && !dont_emit_valign_) {
    text_gizmo_->SetVerticalAlignment(GetQtAlignmentFromOurs(GetVerticalAlignment()));
  }

  super::InputValueChangedEvent(input, element);
}

void TextGeneratorV3::GizmoActivated()
{
  SetStandardValue(kUseArgsInput, false);
  connect(text_gizmo_, &TextGizmo::VerticalAlignmentChanged, this, &TextGeneratorV3::SetVerticalAlignmentUndoable);
  dont_emit_valign_ = true;
}

void TextGeneratorV3::GizmoDeactivated()
{
  SetStandardValue(kUseArgsInput, true);
  disconnect(text_gizmo_, &TextGizmo::VerticalAlignmentChanged, this, &TextGeneratorV3::SetVerticalAlignmentUndoable);
  dont_emit_valign_ = true;
}

void TextGeneratorV3::SetVerticalAlignmentUndoable(Qt::Alignment a)
{
  Core::instance()->undo_stack()->push(new NodeParamSetStandardValueCommand(NodeInput(this, kVerticalAlignmentInput), GetOurAlignmentFromQts(a)), tr("Set Text Vertical Alignment"));
}

}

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

// Renders KLIP's fancy text through the real TextGeneratorV3::GenerateFrame (CPU only).
// Set KLIP_TEXT_PREVIEW=<file.png> to also write a preview sheet.

#include <QFontDatabase>
#include <QGuiApplication>
#include <QImage>
#include <QPainter>
#include <functional>

#include "codec/frame.h"
#include "node/generator/text/textv3.h"
#include "render/job/generatejob.h"
#include "testutil.h"

namespace olive {

using Setup = std::function<void(GenerateJob&)>;
using T3 = TextGeneratorV3;

static const int kW = 1280, kH = 720;

static void Set(GenerateJob &j, const QString &id, NodeValue::Type type, const QVariant &v)
{
  j.Insert(id, NodeValue(type, v));
}

static QImage Render(const Setup &setup, double time = 0.0)
{
  TextGeneratorV3 node;
  GenerateJob job;
  Set(job, T3::kTextInput, NodeValue::kText, QStringLiteral("<p align='center' style='font-size: 110pt; font-weight: bold; color: white;'>KLIP TITLE</p>"));
  Set(job, T3::kSizeInput, NodeValue::kVec2, QVector2D(1200, 400));
  Set(job, T3::kPositionInput, NodeValue::kVec2, QVector2D(0, 0));
  Set(job, T3::kVerticalAlignmentInput, NodeValue::kCombo, int(T3::kVAlignMiddle));
  Set(job, QStringLiteral("klip_time_in"), NodeValue::kFloat, time);
  Set(job, T3::kInDurationInput, NodeValue::kFloat, 1.0);
  Set(job, T3::kOutDurationInput, NodeValue::kFloat, 1.0);
  Set(job, T3::kOutStartInput, NodeValue::kFloat, 4.0);
  setup(job);

  FramePtr frame = Frame::Create();
  frame->set_video_params(VideoParams(kW, kH, PixelFormat::U8, 4));
  frame->allocate();
  node.GenerateFrame(frame, job);
  return QImage(reinterpret_cast<uchar*>(frame->data()), kW, kH, frame->linesize_bytes(), QImage::Format_RGBA8888_Premultiplied).copy();
}

static double Coverage(const QImage &img)
{
  double sum = 0;
  for (int y = 0; y < img.height(); y++) {
    const uchar *line = img.constScanLine(y);
    for (int x = 0; x < img.width(); x++) {
      sum += line[x * 4 + 3];
    }
  }
  return sum / 255.0;
}

static int MaxAlpha(const QImage &img)
{
  int m = 0;
  for (int y = 0; y < img.height(); y++) {
    const uchar *line = img.constScanLine(y);
    for (int x = 0; x < img.width(); x++) {
      m = std::max(m, int(line[x * 4 + 3]));
    }
  }
  return m;
}

static Setup Anim(int in_anim) { return [=](GenerateJob &j){ Set(j, T3::kInAnimInput, NodeValue::kCombo, in_anim); }; }

OLIVE_ADD_TEST(FancyText)
{
  int argc = 1; char arg0[] = "text-tests"; char *argv[] = {arg0, nullptr};
  QGuiApplication app(argc, argv);
  if (QFontDatabase().families().isEmpty()) {
    std::cout << " - skipped: no fonts on this platform (e.g. QT_QPA_PLATFORM=offscreen)";
    OLIVE_TEST_END;
  }

  const QImage plain = Render([](GenerateJob&){});
  const double base = Coverage(plain);
  OLIVE_ASSERT(base > 1000);   // text was drawn

  // Typewriter: nothing at the start, everything once the in animation is done
  OLIVE_ASSERT(Coverage(Render(Anim(T3::kAnimTypewriter), 0.0)) == 0);
  OLIVE_ASSERT(Coverage(Render(Anim(T3::kAnimTypewriter), 2.0)) == base);
  const double half = Coverage(Render(Anim(T3::kAnimTypewriter), 0.5));
  OLIVE_ASSERT(half > 0 && half < base);

  // Per-letter animations end exactly on the static text
  for (int a : {T3::kAnimLettersFade, T3::kAnimLettersSlideUp, T3::kAnimLettersPop}) {
    OLIVE_ASSERT(Coverage(Render(Anim(a), 1.0)) == base);
  }

  // Fade halfway is partly transparent; out animation removes the text at the end
  const int fade_alpha = MaxAlpha(Render(Anim(T3::kAnimFade), 0.2));
  OLIVE_ASSERT(fade_alpha > 50 && fade_alpha < 250);
  OLIVE_ASSERT(Coverage(Render([](GenerateJob &j){ Set(j, T3::kOutAnimInput, NodeValue::kCombo, int(T3::kAnimFade)); }, 5.5)) == 0);

  // Styling adds coverage around the glyphs
  const QImage outlined = Render([](GenerateJob &j){
    Set(j, T3::kOutlineWidthInput, NodeValue::kFloat, 6.0);
    Set(j, T3::kOutlineColorInput, NodeValue::kColor, QVariant::fromValue(Color(0, 0, 0)));
  });
  OLIVE_ASSERT(Coverage(outlined) > base * 1.2);
  const QImage boxed = Render([](GenerateJob &j){
    Set(j, T3::kBoxInput, NodeValue::kBoolean, true);
    Set(j, T3::kBoxColorInput, NodeValue::kColor, QVariant::fromValue(Color(0, 0, 0, 0.6)));
    Set(j, T3::kBoxPaddingInput, NodeValue::kFloat, 24.0);
    Set(j, T3::kBoxRadiusInput, NodeValue::kFloat, 12.0);
  });
  OLIVE_ASSERT(Coverage(boxed) > base * 1.5);

  // Optional preview sheet
  QByteArray preview = qgetenv("KLIP_TEXT_PREVIEW");
  if (!preview.isEmpty()) {
    auto styled = [](GenerateJob &j) {
      Set(j, T3::kOutlineWidthInput, NodeValue::kFloat, 5.0);
      Set(j, T3::kOutlineColorInput, NodeValue::kColor, QVariant::fromValue(Color(0.02, 0.02, 0.05)));
      Set(j, T3::kShadowOpacityInput, NodeValue::kFloat, 0.8);
      Set(j, T3::kShadowColorInput, NodeValue::kColor, QVariant::fromValue(Color(0, 0, 0)));
      Set(j, T3::kShadowDistanceInput, NodeValue::kFloat, 12.0);
      Set(j, T3::kShadowAngleInput, NodeValue::kFloat, 45.0);
      Set(j, T3::kShadowBlurInput, NodeValue::kFloat, 14.0);
    };
    auto gradient = [=](GenerateJob &j) {
      styled(j);
      Set(j, T3::kGradientInput, NodeValue::kBoolean, true);
      Set(j, T3::kGradientTopInput, NodeValue::kColor, QVariant::fromValue(Color(1.0, 0.7, 0.1)));
      Set(j, T3::kGradientBottomInput, NodeValue::kColor, QVariant::fromValue(Color(1.0, 0.05, 0.3)));
    };
    auto boxed_s = [](GenerateJob &j) {
      Set(j, T3::kBoxInput, NodeValue::kBoolean, true);
      Set(j, T3::kBoxColorInput, NodeValue::kColor, QVariant::fromValue(Color(0.0, 0.0, 0.0, 0.65)));
      Set(j, T3::kBoxPaddingInput, NodeValue::kFloat, 28.0);
      Set(j, T3::kBoxRadiusInput, NodeValue::kFloat, 16.0);
    };
    auto with = [](Setup a, Setup b) { return Setup([=](GenerateJob &j){ a(j); b(j); }); };

    struct Cell { const char *label; Setup s; double t; };
    QList<QList<Cell>> rows = {
      {{"Plain", [](GenerateJob&){}, 0}, {"Outline + Shadow", styled, 0}, {"Gradient + Outline", gradient, 0}, {"Background Box", boxed_s, 0}},
      {{"Typewriter 50%", Anim(T3::kAnimTypewriter), 0.5}, {"Letters Fade 40%", with(styled, Anim(T3::kAnimLettersFade)), 0.4},
       {"Letters Slide Up 40%", with(gradient, Anim(T3::kAnimLettersSlideUp)), 0.4}, {"Letters Pop 40%", with(styled, Anim(T3::kAnimLettersPop)), 0.4}},
      {{"Fade 30%", with(styled, Anim(T3::kAnimFade)), 0.3}, {"Slide Up 30%", with(boxed_s, Anim(T3::kAnimSlideUp)), 0.3},
       {"Zoom 30%", with(gradient, Anim(T3::kAnimZoom)), 0.3}, {"Wipe 40%", with(boxed_s, Anim(T3::kAnimWipe)), 0.4}},
    };

    const int cw = 480, ch = 270;
    QImage sheet(cw * 4, (ch + 24) * rows.size(), QImage::Format_RGB32);
    sheet.fill(QColor(20, 20, 24));
    QPainter p(&sheet);
    for (int r = 0; r < rows.size(); r++) {
      for (int c = 0; c < rows[r].size(); c++) {
        QRect cell(c * cw, r * (ch + 24) + 24, cw, ch);
        QLinearGradient bg(cell.topLeft(), cell.bottomRight());
        bg.setColorAt(0, QColor(40, 70, 110)); bg.setColorAt(1, QColor(90, 120, 80));
        p.fillRect(cell.adjusted(2, 0, -2, -2), bg);
        p.drawImage(cell.adjusted(2, 0, -2, -2), Render(rows[r][c].s, rows[r][c].t));
        p.setPen(Qt::white);
        p.drawText(QRect(c * cw + 6, r * (ch + 24), cw - 12, 22), Qt::AlignVCenter, rows[r][c].label);
      }
    }
    p.end();
    sheet.save(QString::fromLocal8Bit(preview));
  }

  OLIVE_TEST_END;
}

}

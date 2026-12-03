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

#include "timeline.h"

#include "panel/panelmanager.h"
#include "panel/project/footagemanagementpanel.h"
#include "widget/toolbar/toolbar.h"

#include <QPushButton>
#include <QSignalBlocker>
#include <QSlider>
#include <QVBoxLayout>
#include <cmath>

#include "core.h"
#include "ui/icons/icons.h"

namespace olive {

TimelinePanel::TimelinePanel(const QString &name) :
  TimeBasedPanel(name)
{
  TimelineWidget* tw = new TimelineWidget(this);
  SetTimeBasedWidget(tw);

  // Tools as a slim strip above the timeline, like Resolve's edit page (the Tools panel is
  // still in the Window menu for anyone who wants it floating)
  QWidget *strip = new QWidget(tw);
  strip->setObjectName(QStringLiteral("TimelineToolStrip"));
  strip->setAttribute(Qt::WA_StyledBackground);
  QHBoxLayout *strip_layout = new QHBoxLayout(strip);
  strip_layout->setContentsMargins(0, 0, 4, 0);
  strip_layout->setSpacing(2);

  Toolbar *tools = new Toolbar(strip);
  tools->ConnectToCore();
  // One row: the flow layout's own minimum (sizeHint() would stack every tool vertically,
  // since Qt asks a height-for-width layout for its height at a single button's width)
  tools->setFixedHeight(tools->layout()->minimumSize().height());
  strip_layout->addWidget(tools, 1);

  // Zoom: - [slider] +, like Resolve/Premiere. Log scale between 0.5 and 4000 px per second.
  const double kMinZoom = 0.5, kMaxZoom = 4000.0;
  auto to_slider = [=](double scale) {
    return qRound(1000.0 * std::log(qBound(kMinZoom, scale, kMaxZoom) / kMinZoom) / std::log(kMaxZoom / kMinZoom));
  };
  QPushButton *zoom_out = new QPushButton(strip);
  zoom_out->setIcon(icon::ZoomOut);
  zoom_out->setToolTip(tr("Zoom Out (-)"));
  connect(zoom_out, &QPushButton::clicked, tw, &TimeBasedWidget::ZoomOut);
  QSlider *zoom = new QSlider(Qt::Horizontal, strip);
  zoom->setRange(0, 1000);
  zoom->setFixedWidth(fontMetrics().height() * 7);
  zoom->setToolTip(tr("Timeline zoom"));
  zoom->setValue(to_slider(tw->GetScale()));
  connect(zoom, &QSlider::valueChanged, tw, [=](int v) {
    tw->SetScaleAndCenterOnPlayhead(kMinZoom * std::pow(kMaxZoom / kMinZoom, v / 1000.0));
  });
  connect(tw, &TimeBasedWidget::ScaleChanged, zoom, [=](double scale) {
    QSignalBlocker block(zoom);
    zoom->setValue(to_slider(scale));
  });
  QPushButton *zoom_in = new QPushButton(strip);
  zoom_in->setIcon(icon::ZoomIn);
  zoom_in->setToolTip(tr("Zoom In (=)"));
  connect(zoom_in, &QPushButton::clicked, tw, &TimeBasedWidget::ZoomIn);
  // One click between timecode and frame numbers (the View menu still has every mode)
  QPushButton *time_mode = new QPushButton(strip);
  time_mode->setToolTip(tr("Show times as timecode or as frame numbers"));
  time_mode->setObjectName(QStringLiteral("TimeModeButton"));
  time_mode->setIcon(icon::Clock);
  time_mode->setCursor(Qt::PointingHandCursor);
  auto update_time_mode = [this, time_mode] {
    time_mode->setText(Core::instance()->GetTimecodeDisplay() == Timecode::kFrames ? tr("Frames") : tr("Timecode"));
  };
  update_time_mode();
  connect(Core::instance(), &Core::TimecodeDisplayChanged, time_mode, update_time_mode);
  connect(time_mode, &QPushButton::clicked, this, [] {
    // Remember which timecode style was in use so switching back restores it
    static Timecode::Display last_timecode = Timecode::kTimecodeNonDropFrame;
    Timecode::Display now = Core::instance()->GetTimecodeDisplay();
    if (now == Timecode::kFrames) {
      Core::instance()->SetTimecodeDisplay(last_timecode);
    } else {
      last_timecode = now;
      Core::instance()->SetTimecodeDisplay(Timecode::kFrames);
    }
  });
  strip_layout->addWidget(time_mode);
  strip_layout->addSpacing(fontMetrics().height() / 2);

  strip_layout->addWidget(zoom_out);
  strip_layout->addWidget(zoom);
  strip_layout->addWidget(zoom_in);

  strip->setFixedHeight(tools->height());
  static_cast<QVBoxLayout*>(tw->layout())->insertWidget(0, strip);

  Retranslate();

  connect(tw, &TimelineWidget::BlockSelectionChanged, this, &TimelinePanel::BlockSelectionChanged);
  connect(tw, &TimelineWidget::RequestCaptureStart, this, &TimelinePanel::RequestCaptureStart);
  connect(tw, &TimelineWidget::RevealViewerInProject, this, &TimelinePanel::RevealViewerInProject);
  connect(tw, &TimelineWidget::RevealViewerInFootageViewer, this, &TimelinePanel::RevealViewerInFootageViewer);
}

void TimelinePanel::SplitAtPlayhead()
{
  timeline_widget()->SplitAtPlayhead();
}

void TimelinePanel::LoadData(const Info &info)
{
  timeline_widget()->RestoreSplitterState(QByteArray::fromBase64(info.at("splitter").toUtf8()));
}

PanelWidget::Info TimelinePanel::SaveData() const
{
  Info i;

  i["splitter"] = timeline_widget()->SaveSplitterState().toBase64();

  return i;
}

void TimelinePanel::SelectAll()
{
  timeline_widget()->SelectAll();
}

void TimelinePanel::DeselectAll()
{
  timeline_widget()->DeselectAll();
}

void TimelinePanel::RippleToIn()
{
  timeline_widget()->RippleToIn();
}

void TimelinePanel::RippleToOut()
{
  timeline_widget()->RippleToOut();
}

void TimelinePanel::EditToIn()
{
  timeline_widget()->EditToIn();
}

void TimelinePanel::EditToOut()
{
  timeline_widget()->EditToOut();
}

void TimelinePanel::DeleteSelected()
{
  timeline_widget()->DeleteSelected(false);
}

void TimelinePanel::RippleDelete()
{
  timeline_widget()->DeleteSelected(true);
}

void TimelinePanel::IncreaseTrackHeight()
{
  timeline_widget()->IncreaseTrackHeight();
}

void TimelinePanel::DecreaseTrackHeight()
{
  timeline_widget()->DecreaseTrackHeight();
}

void TimelinePanel::ToggleLinks()
{
  timeline_widget()->ToggleLinksOnSelected();
}

void TimelinePanel::PasteInsert()
{
  timeline_widget()->PasteInsert();
}

void TimelinePanel::DeleteInToOut()
{
  timeline_widget()->DeleteInToOut(false);
}

void TimelinePanel::RippleDeleteInToOut()
{
  timeline_widget()->DeleteInToOut(true);
}

void TimelinePanel::ToggleSelectedEnabled()
{
  timeline_widget()->ToggleSelectedEnabled();
}

void TimelinePanel::SetColorLabel(int index)
{
  timeline_widget()->SetColorLabel(index);
}

void TimelinePanel::NudgeLeft()
{
  timeline_widget()->NudgeLeft();
}

void TimelinePanel::NudgeRight()
{
  timeline_widget()->NudgeRight();
}

void TimelinePanel::MoveInToPlayhead()
{
  timeline_widget()->MoveInToPlayhead();
}

void TimelinePanel::MoveOutToPlayhead()
{
  timeline_widget()->MoveOutToPlayhead();
}

void TimelinePanel::RenameSelected()
{
  timeline_widget()->RenameSelectedBlocks();
}

void TimelinePanel::InsertFootageAtPlayhead(const QVector<ViewerOutput *> &footage)
{
  timeline_widget()->InsertFootageAtPlayhead(footage);
}

void TimelinePanel::OverwriteFootageAtPlayhead(const QVector<ViewerOutput *> &footage)
{
  timeline_widget()->OverwriteFootageAtPlayhead(footage);
}

void TimelinePanel::Retranslate()
{
  TimeBasedPanel::Retranslate();

  SetTitle(tr("Timeline"));
}

}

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

#include "about.h"

#include <QApplication>
#include <QDialogButtonBox>
#include <QLabel>
#include <QVBoxLayout>

#include "common/qtutils.h"
#include "config/config.h"

namespace olive {

AboutDialog::AboutDialog(bool welcome_dialog, QWidget *parent) :
  QDialog(parent)
{
  if (welcome_dialog) {
    setWindowTitle(tr("Welcome to %1").arg(QApplication::applicationName()));
  } else {
    setWindowTitle(tr("About %1").arg(QApplication::applicationName()));
  }

  QFontMetrics fm = fontMetrics();

  QVBoxLayout* layout = new QVBoxLayout(this);
  layout->setContentsMargins(fm.height(), fm.height(), fm.height(), fm.height());

  QHBoxLayout *horiz_layout = new QHBoxLayout();
  horiz_layout->setContentsMargins(fm.height(), fm.height(), fm.height(), fm.height());
  horiz_layout->setSpacing(fm.height()*2);

  QLabel* icon = new QLabel(QStringLiteral("<html><img src=':/graphics/olive-splash.png'></html>"));
  icon->setAlignment(Qt::AlignCenter);
  horiz_layout->addWidget(icon);

  // Construct About text
  QLabel* label =
      new QLabel(QStringLiteral("<html><head/><body>"
                                "<p><b>%1</b> %2</p>" // AppName (version identifier)
                                "<p>%3</p>" // First statement
                                "<p>Made by Utkarsh, 2026.</p>"
                                "<p><span style=\"color: gray;\">Based on Olive Video Editor by the Olive Team.</span></p>"
                                "</body></html>").arg(QApplication::applicationName(),
                                                      QApplication::applicationVersion(),
                                                      tr("%1 is a free, open source video editor for editing and VFX. "
                                                         "Licensed under the GNU GPL Version 3.")
                                                        .arg(QApplication::applicationName())));

  // Set text formatting
  label->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
  label->setWordWrap(true);
  label->setOpenExternalLinks(true);
  label->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Minimum);
  label->setTextInteractionFlags(Qt::TextSelectableByMouse | Qt::LinksAccessibleByMouse);
  label->setCursor(Qt::IBeamCursor);
  horiz_layout->addWidget(label);

  layout->addLayout(horiz_layout);

  layout->addWidget(new QLabel());

  QHBoxLayout *btn_layout = new QHBoxLayout();
  btn_layout->setContentsMargins(0, 0, 0, 0);
  btn_layout->setSpacing(0);

  if (welcome_dialog) {
    dont_show_again_checkbox_ = new QCheckBox(tr("Don't show this message again"));
    btn_layout->addWidget(dont_show_again_checkbox_);
  } else {
    dont_show_again_checkbox_ = nullptr;
  }

  QDialogButtonBox* buttons = new QDialogButtonBox(QDialogButtonBox::Ok, this);
  if (!welcome_dialog) {
    buttons->setCenterButtons(true);
  }
  btn_layout->addWidget(buttons);

  layout->addLayout(btn_layout);

  connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);

  setFixedSize(sizeHint());
}

void AboutDialog::accept()
{
  if (dont_show_again_checkbox_ && dont_show_again_checkbox_->isChecked()) {
    OLIVE_CONFIG("ShowWelcomeDialog") = false;
  }

  QDialog::accept();
}

}

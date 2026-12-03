/***

  KLIP Video Editor - based on Olive Non-Linear Video Editor
  Copyright (C) 2026 Utkarsh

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

#include "darktitlebars.h"

#include <QApplication>
#include <QEvent>
#include <QWidget>

#ifdef Q_OS_WINDOWS
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <dwmapi.h>
#pragma comment(lib, "dwmapi.lib")
#endif

namespace olive {

#ifdef Q_OS_WINDOWS
namespace {

class DarkTitleBarFilter : public QObject
{
public:
  using QObject::QObject;

protected:
  bool eventFilter(QObject *o, QEvent *e) override
  {
    if (e->type() == QEvent::Show) {
      QWidget *w = qobject_cast<QWidget*>(o);
      if (w && w->isWindow()) {
        BOOL dark = qApp->palette().window().color().lightness() < 128;
        HWND hwnd = reinterpret_cast<HWND>(w->winId());
        // 20 = DWMWA_USE_IMMERSIVE_DARK_MODE; Windows 10 before 20H1 used 19
        if (FAILED(DwmSetWindowAttribute(hwnd, 20, &dark, sizeof(dark)))) {
          DwmSetWindowAttribute(hwnd, 19, &dark, sizeof(dark));
        }
      }
    }
    return false;
  }
};

}
#endif

void InstallDarkTitleBars()
{
#ifdef Q_OS_WINDOWS
  qApp->installEventFilter(new DarkTitleBarFilter(qApp));
#endif
}

}

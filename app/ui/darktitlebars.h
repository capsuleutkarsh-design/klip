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

#ifndef DARKTITLEBARS_H
#define DARKTITLEBARS_H

namespace olive {

/// On Windows 10 (20H1+) and 11, gives every top-level window a dark title bar while a dark
/// theme is active. No-op elsewhere.
void InstallDarkTitleBars();

}

#endif // DARKTITLEBARS_H

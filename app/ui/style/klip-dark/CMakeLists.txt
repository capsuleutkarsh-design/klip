# KLIP Video Editor - based on Olive Non-Linear Video Editor
# Copyright (C) 2022 Olive Team, 2026 Utkarsh
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program.  If not, see <http://www.gnu.org/licenses/>.

# KLIP Dark has its own palette and stylesheet but reuses Olive Dark's (white) icon set
set(OLIVE_DARK_PNG ${CMAKE_CURRENT_SOURCE_DIR}/../olive-dark/png)
file(GLOB ICONS RELATIVE ${OLIVE_DARK_PNG} ${OLIVE_DARK_PNG}/*.png)
set(QRC_BODY "")
foreach(ICON_FILE ${ICONS})
  string(APPEND QRC_BODY "<file alias=\"png/${ICON_FILE}\">${OLIVE_DARK_PNG}/${ICON_FILE}</file>\n")
endforeach()
foreach(FILE palette.ini style.css check.png close.png close-hover.png)
  string(APPEND QRC_BODY "<file>${FILE}</file>\n")
  configure_file("${FILE}" "${FILE}" COPYONLY)
endforeach()
configure_file(res.qrc.in res.qrc @ONLY)

set(OLIVE_RESOURCES
  ${OLIVE_RESOURCES}
  ${CMAKE_CURRENT_BINARY_DIR}/res.qrc
  PARENT_SCOPE
)

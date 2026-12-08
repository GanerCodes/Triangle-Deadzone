#!/bin/bash -e
{ cd "${0%/*}"

SU="$(which doas || which sudo)"
"$SU" modprobe -r xpad || :
"$SU" modprobe xpad g_deadzone=3 g_corner="${1:-35}" g_side_outer=33 g_side_inner=23 g_side_depth=5
echo Enabled!

exit $?; }
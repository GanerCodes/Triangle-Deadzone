#include <linux/math64.h>

static int g_deadzone   =  3; module_param(g_deadzone  , int, 0644);
static int g_corner     = 35; module_param(g_corner    , int, 0644);
static int g_side_outer = 35; module_param(g_side_outer, int, 0644);
static int g_side_inner = 25; module_param(g_side_inner, int, 0644);
static int g_side_depth = 15; module_param(g_side_depth, int, 0644);
MODULE_PARM_DESC(g_deadzone  , "Center deadzone percent"         );
MODULE_PARM_DESC(g_corner    , "Corner expansion percent"        );
MODULE_PARM_DESC(g_side_outer, "Outer edge triangle size percent");
MODULE_PARM_DESC(g_side_inner, "Inner edge triangle size percent");
MODULE_PARM_DESC(g_side_depth, "Edge triangle depth percent"     );

#define XPAD_FP_ONE 32768LL
static void xpad_corner_expand(__s16 *x, __s16 *y) { // Refactoring of AI slop translation of python
  int deadzone_pct   = READ_ONCE(g_deadzone  );
  int corner_pct     = READ_ONCE(g_corner    );
  int side_outer_pct = READ_ONCE(g_side_outer);
  int side_inner_pct = READ_ONCE(g_side_inner);
  int side_depth_pct = READ_ONCE(g_side_depth);

  s64 one = XPAD_FP_ONE;
  s64 deadzone   = div_s64((s64)deadzone_pct   * one, 100);
  s64 corner     = div_s64((s64)corner_pct     * one, 100);
  s64 side_outer = div_s64((s64)side_outer_pct * one, 100);
  s64 side_inner = div_s64((s64)side_inner_pct * one, 100);
  s64 side_depth = div_s64((s64)side_depth_pct * one, 100);

  s64 xx=*x, yy=*y;
  s64 mag,new_mag;
  s64 l,l1,l2,a;
  s64 ax,ay,tmp;
  int c = 0;

  mag = int_sqrt64((u64)(xx * xx + yy * yy));
  if(mag<=deadzone) { *x = 0;
                      *y = 0;
                      return; }

  new_mag = div_s64((one + deadzone) * (mag - deadzone), one);
  xx = div_s64(new_mag*xx, (s32)mag);
  yy = div_s64(new_mag*yy, (s32)mag);

  if((xx<0 ?-xx: xx) < one/2) {
    if(yy>=0) { xx = -xx;
                yy = -yy;
                c  = 1; } }
  else {
    if(xx<0)  { tmp = xx;
                xx  = yy;
                yy  = tmp;
                c   = 2; }
    else      { tmp = xx;
                xx  = -yy;
                yy  = -tmp;
                c   = 3; } }

  if(side_depth > 0 && yy <= side_depth-one) {
    l = (xx ?(xx<0 ?-1: 1): 0) * div_s64((side_depth - yy - one) * one, (s32)side_depth);
    l2 = div_s64(l*side_outer, (s32)one);
    ax = xx<0 ?-xx: xx;
    ay = l2<0 ?-l2: l2;
    if(ax <= ay) {
      l1 = div_s64(l*side_inner, (s32)one);
      ay = l1<0 ?-l1: l1;
      xx = ax<=ay||l1==l2 ?0: div64_s64(l2*(xx-l1), l2-l1); } }

  switch(c) { case 1: xx = -xx;
                      yy = -yy;
                      break;
              case 2: tmp = xx;
                      xx = yy;
                      yy = tmp;
                      break;
              case 3: tmp = xx;
                      xx = -yy;
                      yy = -tmp;
                      break; }

  ax = xx<0 ?-xx: xx;
  ay = yy<0 ?-yy: yy;

  a = 3*(ax + ay + 2*(corner - one));
  a = a>0 ?div_s64(a,2): 0;
  
  xx = (xx<0 ?-1: xx>0 ?1: 0) * (ax+a > one ?one: ax+a);
  yy = (yy<0 ?-1: yy>0 ?1: 0) * (ay+a > one ?one: ay+a);

  if(xx >  32767) xx =  32767;
  if(xx < -32768) xx = -32768;
  if(yy >  32767) yy =  32767;
  if(yy < -32768) yy = -32768;
  *x = (__s16)xx;
  *y = (__s16)yy; }
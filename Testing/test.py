DEADZONE   =  3
CORNER     = 35
SIDE_OUTER = 35
SIDE_INNER = 25
SIDE_DEPTH = 15
# above are runtime modifiable

def xpad_corner_expand(x,y):
  deadzone   = DEADZONE   / 100
  corner     = CORNER     / 100
  side_outer = SIDE_OUTER / 100
  side_inner = SIDE_INNER / 100
  side_depth = SIDE_DEPTH / 100
  
  # hole in center
  mag = (x**2+y**2)**.5
  if mag<=deadzone: return (0,0)
  new_mag = (1+deadzone)*(mag-deadzone)
  x,y = new_mag*(x/mag),new_mag*(y/mag)
  
  # sides
  c=0
  if abs(x)<0.5:
    if y>=0:
      x,y,c = -x,-y,1
  else:
    if x<0:
      x,y,c = y,x,2
    else:
      x,y,c = -y,-x,3
  if y<=side_depth-1:
    l = (x and 1-2*(x<0))*(1-(y+1)/side_depth)
    l2 = l*side_outer
    if abs(x)<=abs(l2):
      l1 = l*side_inner
      x = 0 if abs(x)<=abs(l1) else l2*(x-l1)/(l2-l1)
  match c:
    case 1: x,y = -x,-y
    case 2: x,y = y,x
    case 3: x,y = -y,-x
  
  # corners
  a = max(3*((abs(x)+abs(y))/2 + corner - 1), 0)
  x = (x and 1-2*(x<0))*min(abs(x)+a,1)
  y = (y and 1-2*(y<0))*min(abs(y)+a,1)
  return x,y

print(xpad_corner_expand(-.9,.103))
print(xpad_corner_expand(0.932,0.171))
#include "gxlight.h"

gxLight::gxLight( gxScene *s,int t ):
type(t==LIGHT_POINT || t==LIGHT_SPOT ? t : LIGHT_DISTANT),
color{1,1,1},range(1000),position{0,0,0},direction{0,0,1},
inner_angle(0),outer_angle(1.5707963f),scene(s){
}

gxLight::~gxLight(){
}

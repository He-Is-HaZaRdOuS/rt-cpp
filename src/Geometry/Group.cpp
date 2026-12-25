#include "Geometry/Group.h"

bool Group::intersect(Ray ray, Hit& hit, const f32 tmin, const f32 tmax) const {
    for(auto const& obj : m_objects) {
        obj->intersect(ray, hit, tmin, tmax);
    }
    return hit.didHit;
}

void Group::shift(const Vector4 &offset) {
    /*nothing*/
}

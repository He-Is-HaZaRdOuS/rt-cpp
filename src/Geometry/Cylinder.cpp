#include "Geometry/Cylinder.h"
#include <cmath>

bool Cylinder::intersect(Ray ray, Hit& hit, const f32 tmin, const f32 tmax) const {
    Vector3 axis = m_axis.getVec3();
    axis.normalize();
    const Vector3 direction = ray.m_direction.getVec3();
    const Vector3 offset = (ray.m_origin - m_center).getVec3();

    const f32 directionAxial = direction.dot(axis);
    const f32 offsetAxial = offset.dot(axis);
    const Vector3 directionRadial = direction - directionAxial * axis;
    const Vector3 offsetRadial = offset - offsetAxial * axis;

    f32 t = FLT_MAX;
    Vector3 normal;

    // Intersection with cylinder side
    const f32 a = directionRadial.length2();
    const f32 b = 2.0f * offsetRadial.dot(directionRadial);
    const f32 c = offsetRadial.length2() - m_radius * m_radius;
    const f32 discriminant = b * b - 4.0f * a * c;
    if(a > FLT_EPSILON && discriminant >= 0.0f) {
        const f32 sqrtd = sqrtf(discriminant);
        for(const f32 root : {(-b - sqrtd) / (2.0f * a), (-b + sqrtd) / (2.0f * a)}) {
            const f32 h = offsetAxial + root * directionAxial;
            if(root >= tmin && root < t && h >= 0.0f && h <= m_height) {
                t = root;
                normal = offsetRadial + root * directionRadial;
            }
        }
    }

    // Intersection with cylinder caps
    if(fabsf(directionAxial) > FLT_EPSILON) {
        for(const f32 h : {0.0f, m_height}) {
            const f32 root = (h - offsetAxial) / directionAxial;
            if(root >= tmin && root < t && (offsetRadial + root * directionRadial).length2() <= m_radius * m_radius) {
                t = root;
                normal = (h == 0.0f) ? -axis : axis;
            }
        }
    }

    /* if t-distance inside hit is smaller than current hit distance, do nothing */
    if(t > tmax || hit.get_t() < t) {
        return false;
    }

    normal.normalize();
    hit.set_t(t);
    hit.m_Point = (ray.m_origin + ray.m_direction * t).getVec3();
    hit.set_normal(normal);
    hit.m_OutwardNormal = direction.dot(normal) < 0;
    hit.m_MaterialIndex = m_MaterialIndex;
    hit.m_Id = m_Id;
    hit.didHit = true;
    return true;
}

void Cylinder::shift(const Vector4 &offset) {
    /*nothing*/
}
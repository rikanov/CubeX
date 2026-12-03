#include "geometry.h"
#include <cmath>
Vector cross(Vector a, Vector b)
    {
        return { a[1]*b[2] - a[2]*b[1], a[2]*b[0] - a[0]*b[2], a[0]*b[1] - a[1]*b[0] };
    }

float dot(Vector a,Vector b)
    {
        return a[0]*b[0] + a[1]*b[1] + a[2]*b[2];
    }

Vector unit(Vector a)
    {
        float d = std::sqrt( dot(a, a) );
        for( auto& x : a )
        {
            x /= d;
        }

        return a;
    }

Matrix multiply(const Matrix& a, const Matrix& b)
    {
        Matrix c{};
        for(int j=0;j<4;++j) for(int i=0;i<4;++i) for(int k=0;k<4;++k)
        {
            c[ j*4+i ] += a[ k*4 + i ] * b[ j*4 + k ];
        }
        return c;
    }

Rotation rotationMatrix(int axis, float angle)
    {
        Rotation r = identity;
        const int u = axis % 3, v = (axis + 1) % 3;
        const float c = std::cos(angle), s = std::sin(angle);
        r[3*u+u] = r[3*v+v] = c;
        r[3*u+v] = s;
        r[3*v+u] = -s;
        return r;
    }
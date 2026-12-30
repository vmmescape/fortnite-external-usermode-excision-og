#pragma once 
#include <cassert>
#include <random>
#include <numbers>
#include <immintrin.h>

constexpr auto flt_max = 3.402823466e+38F;
constexpr auto flt_min = 1.175494351e-38F; 

#define M_PI 3.14159265358979323846f

namespace uemath
{


	struct fquat
	{
		double x;
		double y;
		double z;
		double w;
	};


	struct _matrix {
		union {
			struct {
				float        _11, _12, _13, _14;
				float        _21, _22, _23, _24;
				float        _31, _32, _33, _34;
				float        _41, _42, _43, _44;

			};
			float m[4][4];
		};
	};

	static float powf_(float _X, float _Y)
	{
		return (_mm_cvtss_f32(_mm_pow_ps(_mm_set_ss(_X), _mm_set_ss(_Y))));
	}

	static float sqrtf_(float _X) {
		return (_mm_cvtss_f32(_mm_sqrt_ps(_mm_set_ss(_X))));
	}

    inline double degree_to_radian(double degree) {
        return static_cast<double>(degree * (M_PI / 180));
    }
}

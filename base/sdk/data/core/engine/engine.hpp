#pragma once 
#include <windows.h>
#include <d3d9.h>          // For Direct3D 9
#include <d3d11.h>         // Or whichever version you're using
#include <dxva2api.h>      // For authenticated channels
#include <initguid.h> 
#include <corecrt_math_defines.h>
#include <xmmintrin.h>
#include <immintrin.h>
#include <mutex>
#include <shared_mutex>
#include "../math/math.hpp"
#include "../../../../../third_party/kernel/kernel_defines/kernel_defines.hpp"

namespace uengine {

	

	template < class type >
	class tarray
	{
	public:
		tarray() : data(), count(), max_count() {}
		tarray(type* data, std::uint32_t count, std::uint32_t max_count) :
			data(data), count(count), max_count(max_count) {
		}

		__forceinline type get(std::uintptr_t idx)
		{
			
			ADVANCED_PRINT();
			return exc->read < type >(
				std::bit_cast <std::uintptr_t> (this->data) + (idx * sizeof(type))
			);
		}

		__forceinline std::vector < type > get_itter()
		{
			
			ADVANCED_PRINT();
			if (this->count > this->max_count)
				return { };

			try {
				std::vector < type > buffer(this->count);

				exc->read_array(
					reinterpret_cast <std::uintptr_t> (this->data),
					buffer.data(),
					sizeof(type) * this->count
				);

				return buffer;
			}
			catch (std::bad_alloc& e) {
				return { };
			}
		}

		__forceinline type operator[](std::uintptr_t idx) const
		{
			
			ADVANCED_PRINT();
			return exc->read<type>(
				std::bit_cast<std::uintptr_t>(this->data) + (idx * sizeof(type))
			);
		}

		__forceinline std::uintptr_t get_addr()
		{
			
			ADVANCED_PRINT();
			return reinterpret_cast <std::uintptr_t> (this->data);
		}

		__forceinline std::uint32_t size() const
		{
			
			ADVANCED_PRINT();
			return this->count;
		};

		__forceinline std::uint32_t max_size() const
		{
			
			ADVANCED_PRINT();
			return this->max_count;
		};

		__forceinline bool is_valid_index(std::int32_t index) const
		{
			
			ADVANCED_PRINT();
			return this->index >= 0 && index < count;
		};

		__forceinline bool is_valid() const
		{
			
			ADVANCED_PRINT();
			return this->data != nullptr;
		};

		type* data;
		std::uint32_t count;
		std::uint32_t max_count;
	};


	inline auto to_multiplication(D3DMATRIX matrix_one, D3DMATRIX matrix_two) -> D3DMATRIX {
		
		ADVANCED_PRINT();
		D3DMATRIX result{ };

		for (int row = 0; row < 4; ++row) {
			for (int col = 0; col < 4; ++col) {
				result.m[row][col] = 0.0;
				for (int i = 0; i < 4; ++i) {
					result.m[row][col] += matrix_one.m[row][i] * matrix_two.m[i][col];
				}
			}
		}

		return result;
	}



	class fvector {
	public:

		fvector() : x(0.f), y(0.f), z(0.f) {}

		fvector(double _x, double _y, double _z) : x(_x), y(_y), z(_z) {}

		~fvector() {}

		double x;
		double y;
		double z;

		inline double dot(fvector v) {
			return x * v.x + y * v.y + z * v.z;
		}

		double distance_to(fvector v) const { return sqrt(pow(v.x - x, 2.0) + pow(v.y - y, 2.0) + pow(v.z - z, 2.0)) / 100.0; }

		inline double distance(fvector v) {
			return double(sqrtf(powf(v.x - x, 2.0) + powf(v.y - y, 2.0) + powf(v.z - z, 2.0)));
		}

		[[nodiscard]] inline double vector_scalar(const fvector& v) {
			return x * v.x + y * v.y + z * v.z;
		}

		inline double length() const {
			return sqrt(x * x + y * y + z * z);
		}

		fvector operator + (fvector v) {
			return fvector(x + v.x, y + v.y, z + v.z);
		}

		fvector operator - (fvector v) {
			return fvector(x - v.x, y - v.y, z - v.z);
		}

		fvector operator-(const fvector& other) const {
			return { x - other.x, y - other.y, z - other.z };
		}


		fvector operator * (double number) const {
			return fvector(x * number, y * number, z * number);
		}

		fvector operator / (double number) const {
			return fvector(x / number, y / number, z / number);
		}

		fvector& operator *= (double number) {
			x *= number;
			y *= number;
			z *= number;
			return *this;
		}

		void add_scale(const fvector& v, float scale) {
			x += v.x * scale;
			y += v.y * scale;
			z += v.z * scale;
		}

		bool is_zero() {
			return x == 0 && y == 0 && z == 0;
		}

		fvector normalize() const {
			double len = length();
			if (len == 0) return fvector(0, 0, 0);
			return fvector(x / len, y / len, z / len);
		}
	};

	class fvector2d {
	public:
		double x, y;

		bool is_valid() const { return this->x && this->y; }

		bool in_screen() const {
			if (this->x < 1920 && this->y < 1080)
				return true;
			return false;
		}
		
		fvector2d(double x = 0.0, double y = 0.0) : x(x), y(y) {}

		fvector2d operator + (const fvector2d& v) const {
			return fvector2d(x + v.x, y + v.y);
		}

		fvector2d operator - (const fvector2d& v) const {
			return fvector2d(x - v.x, y - v.y);
		}

		fvector2d operator * (double scalar) const {
			return fvector2d(x * scalar, y * scalar);
		}

		bool is_zero() const {
			return x == 0.0 && y == 0.0;
		}
	};

	class frotator {
	public:
		frotator() : pitch(0), yaw(0), roll(0) {}
		frotator(double Pitch, double Yaw, double Roll) : pitch(Pitch), yaw(Yaw), roll(Roll) {}

		frotator operator + (const frotator& other) const { return { this->pitch + other.pitch, this->yaw + other.yaw, this->roll + other.roll }; }
		frotator operator - (const frotator& other) const { return { this->pitch - other.pitch, this->yaw - other.yaw, this->roll - other.roll }; }
		frotator operator * (double offset) const { return { this->pitch * offset, this->yaw * offset, this->roll * offset }; }
		frotator operator / (double offset) const { return { this->pitch / offset, this->yaw / offset, this->roll / offset }; }

		frotator& operator = (const double other) { this->pitch = other; this->yaw = other; this->roll = other; return *this; }
		frotator& operator *= (const double other) { this->pitch *= other; this->yaw *= other; this->roll *= other; return *this; }
		frotator& operator /= (const double other) { this->pitch /= other; this->yaw /= other; this->roll /= other; return *this; }

		frotator& operator = (const frotator& other) { this->pitch = other.pitch; this->yaw = other.yaw; this->roll = other.roll; return *this; }
		frotator& operator += (const frotator& other) { this->pitch += other.pitch; this->yaw += other.yaw; this->roll += other.roll; return *this; }
		frotator& operator -= (const frotator& other) { this->pitch -= other.pitch; this->yaw -= other.yaw; this->roll -= other.roll; return *this; }
		frotator& operator /= (const frotator& other) { this->pitch /= other.pitch; this->yaw /= other.yaw; this->roll /= other.roll; return *this; }

		operator bool() const { return this->pitch != 0 && this->yaw != 0 && this->roll != 0; }

		friend bool operator == (const frotator& a, const frotator& b) { return a.pitch == b.pitch && a.yaw == b.yaw && a.roll == b.roll; }
		friend bool operator != (const frotator& a, const frotator& b) { return !(a == b); }

		frotator get() const {
			return frotator(pitch, yaw, roll);
		}

		void set(double _Pitch, double _Yaw, double _Roll) {
			pitch = _Pitch;
			yaw = _Yaw;
			roll = _Roll;
		}

		frotator normalize() const {
			frotator result = get();

			if (std::isfinite(result.pitch) && std::isfinite(result.yaw) && std::isfinite(result.roll)) {
				result.pitch = std::clamp(result.pitch, -89.0, 89.0);
				result.yaw = std::clamp(result.yaw, -180.0, 180.0);
				result.roll = 0.0;
			}

			return result;
		}

		double length() const {
			
			ADVANCED_PRINT();
			return std::sqrt(pitch * pitch + yaw * yaw + roll * roll);
		}

		double dot(const frotator& V) const {
			
			ADVANCED_PRINT(); return pitch * V.pitch + yaw * V.yaw + roll * V.roll;
		}

		double distance(const frotator& V) const {
			
			ADVANCED_PRINT();
			return std::sqrt(std::pow(V.pitch - this->pitch, 2.0) + std::pow(V.yaw - this->yaw, 2.0) + std::pow(V.roll - this->roll, 2.0));
		}

		double pitch;
		double yaw;
		double roll;
	};

	
	struct fplane : fvector {
		double w = 0;

		fplane() : fvector(), w(0.0) {}
		fplane(double X, double Y, double Z, double W) : fvector(X, Y, Z), w(W) {}
	};


	struct CameraInformation {
		fvector location;
		frotator rotation;
		float fov;
	}; inline CameraInformation camera1;

	struct camera_struct {
		double a; //0x0000
		char pad_0008[24]; //0x0008
		double b; //0x0020
		char pad_0028[424]; //0x0028
		double c; //0x01D0

	} inline camera_rot;

	struct ftransform {
		fplane rotation;
		fvector translation;
		std::uint8_t pad[8];
		fvector scale;
		std::uint8_t pad2[8];

		auto to_matrix() const -> D3DMATRIX {
			
			ADVANCED_PRINT();
			fvector scale_3d
			(
				(scale.x == 0.0) ? 1.0 : scale.x,
				(scale.y == 0.0) ? 1.0 : scale.y,
				(scale.z == 0.0) ? 1.0 : scale.z
			);
			double x2 = rotation.x + rotation.x;
			double y2 = rotation.y + rotation.y;
			double z2 = rotation.z + rotation.z;
			double xx2 = rotation.x * x2;
			double yy2 = rotation.y * y2;
			double zz2 = rotation.z * z2;
			double yz2 = rotation.y * z2;
			double wx2 = rotation.w * x2;
			double xy2 = rotation.x * y2;
			double wz2 = rotation.w * z2;
			double xz2 = rotation.x * z2;
			double wy2 = rotation.w * y2;

			D3DMATRIX matrix;

			matrix._41 = translation.x;
			matrix._42 = translation.y;
			matrix._43 = translation.z;

			matrix._11 = (1.0 - (yy2 + zz2)) * scale_3d.x;
			matrix._22 = (1.0 - (xx2 + zz2)) * scale_3d.y;
			matrix._33 = (1.0 - (xx2 + yy2)) * scale_3d.z;

			matrix._32 = (yz2 - wx2) * scale_3d.z;
			matrix._23 = (yz2 + wx2) * scale_3d.y;

			matrix._21 = (xy2 - wz2) * scale_3d.y;
			matrix._12 = (xy2 + wz2) * scale_3d.x;

			matrix._31 = (xz2 + wy2) * scale_3d.z;
			matrix._13 = (xz2 - wy2) * scale_3d.x;

			matrix._14 = 0.0f;
			matrix._24 = 0.0f;
			matrix._34 = 0.0f;
			matrix._44 = 1.0f;

			return matrix;
		}
	};


	class cam_data {
	public:
		frotator rotation{ };
		fvector location{ };

		float field_of_view;
	}; inline cam_data camera;

	#define m_pi 3.14159265358979323846f

	struct alignas (16) matrix_elements {
		double m11, m12, m13, m14;
		double m21, m22, m23, m24;
		double m31, m32, m33, m34;
		double m41, m42, m43, m44;

		matrix_elements() : m11(0), m12(0), m13(0), m14(0),
			m21(0), m22(0), m23(0), m24(0),
			m31(0), m32(0), m33(0), m34(0),
			m41(0), m42(0), m43(0), m44(0) {
		}
	};

	struct alignas (16) matrix {
		union {
			matrix_elements elements;
			double m[4][4];
		};

		matrix() : elements() {}

		double& operator () (std::size_t row, std::size_t col) { return m[row][col]; }
		const double& operator () (std::size_t row, std::size_t col) const { return m[row][col]; }
	};

	struct alignas (16) fmatrix : public matrix {
		fplane x_plane;
		fplane y_plane;
		fplane z_plane;
		fplane w_plane;

		fmatrix() : matrix(), x_plane(), y_plane(), z_plane(), w_plane() {}
	};


	inline static auto to_rotation_matrix5(uengine::frotator rotation) -> D3DMATRIX {
		auto rad_pitch = (rotation.pitch * float(std::numbers::pi) / 180.f);
		auto rad_yaw = (rotation.yaw * float(std::numbers::pi) / 180.f);
		auto rad_roll = (rotation.roll * float(std::numbers::pi) / 180.f);

		auto sp = sinf(rad_pitch);
		auto cp = cosf(rad_pitch);
		auto sy = sinf(rad_yaw);
		auto cy = cosf(rad_yaw);
		auto sr = sinf(rad_roll);
		auto cr = cosf(rad_roll);

		D3DMATRIX matrix;
		matrix.m[0][0] = cp * cy;
		matrix.m[0][1] = cp * sy;
		matrix.m[0][2] = sp;
		matrix.m[0][3] = 0.f;

		matrix.m[1][0] = sr * sp * cy - cr * sy;
		matrix.m[1][1] = sr * sp * sy + cr * cy;
		matrix.m[1][2] = -sr * cp;
		matrix.m[1][3] = 0.f;

		matrix.m[2][0] = -(cr * sp * cy + sr * sy);
		matrix.m[2][1] = cy * sr - cr * sp * sy;
		matrix.m[2][2] = cr * cp;
		matrix.m[2][3] = 0.f;

		matrix.m[3][0] = 0.0f;
		matrix.m[3][1] = 0.0f;
		matrix.m[3][2] = 0.0f;
		matrix.m[3][3] = 1.f;

		return matrix;
	}

	static inline float degree_to_radian1(float degree) {
		
		ADVANCED_PRINT();
		return degree * (M_PI / 180);
	}

	static inline void angle_rotation(const uengine::fvector& angles, uengine::fvector* forward)
	{
		
		ADVANCED_PRINT();
		float	sp, sy, cp, cy;

		sy = sin(degree_to_radian1(angles.y));
		cy = cos(degree_to_radian1(angles.y));

		sp = sin(degree_to_radian1(angles.x));
		cp = cos(degree_to_radian1(angles.x));

		forward->x = cp * cy;
		forward->y = cp * sy;
		forward->z = -sp;
	}

	class utilities
	{
	public:
		static bool in_screen(fvector2d bone);
		static double get_cross_distance(double x1, double y1, double x2, double y2);
		static bool is_shotable(fvector lur, fvector wl);
	};



} 
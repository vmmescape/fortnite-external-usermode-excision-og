#include "uenginec.hxx"

auto uengine::m_engine::get_view_state( ) -> std::uintptr_t
{
	
	ADVANCED_PRINT();
	uengine::tarray< std::uintptr_t > view_state = exc->read< uengine::tarray< std::uintptr_t > >( std::uintptr_t ( m_class::m_e_cache.local_player + 0xD0 ) );
	return view_state.get( 1 );
}

//auto uengine::m_engine::queuery_camera( ) -> void
//{
//	
//	ADVANCED_PRINT();
//	if ( !get_view_state( ) )
//		return;
//
//	auto projection = exc->read< uengine::fmatrix>(get_view_state( ) + 0x930);
//	auto radians = 2.0f * std::atanf(1.0f / static_cast<float> ( exc->read< double >( get_view_state( ) + 0x730 ) ) );
//
//	uengine::camera.rotation.pitch = std::asin( projection.z_plane.w ) * 180.0f / m_pi;
//	uengine::camera.rotation.yaw = std::atan2( projection.y_plane.w, projection.x_plane.w ) * 180.0f / m_pi;
//	uengine::camera.rotation.roll = 0.0f;
//
//	uengine::camera.location = { projection.m[ 3 ][ 0 ], projection.m[ 3 ][ 1 ], projection.m[ 3 ][ 2 ] };
//
//	uengine::camera.field_of_view = radians * 180.0f / m_pi;
//}

void uengine::m_engine::queuery_camera() {
	if (!get_view_state())
		return;

	auto projection = exc->read< uengine::fmatrix>(get_view_state() + 0x940);
	auto radians = 2.0f * std::atanf(1.0f / static_cast<float> (exc->read< double >(get_view_state() + 0x740)));

	uengine::camera.rotation.pitch = std::asin(projection.z_plane.w) * 180.0f / std::numbers::pi;
	uengine::camera.rotation.yaw = std::atan2(projection.y_plane.w, projection.x_plane.w) * 180.0f / std::numbers::pi;
	uengine::camera.rotation.roll = 0.0f;

	uengine::camera.location.x = projection.m[3][0];
	uengine::camera.location.y = projection.m[3][1];
	uengine::camera.location.z = projection.m[3][2];

	uengine::camera.field_of_view = radians * 180.0f / m_pi;
}



#define m_pi 3.14159265358979323846f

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

inline _matrix matrix1(uengine::fvector Vec4, uengine::fvector origin = uengine::fvector(0, 0, 0))
{
	
	ADVANCED_PRINT();
	double rad_pitch = (Vec4.x * double(m_pi) / 180.f);
	double rad_yaw = (Vec4.y * double(m_pi) / 180.f);
	double rad_roll = (Vec4.z * double(m_pi) / 180.f);

	double sp = sinf(rad_pitch);
	double cp = cosf(rad_pitch);
	double sy = sinf(rad_yaw);
	double cy = cosf(rad_yaw);
	double sr = sinf(rad_roll);
	double cr = cosf(rad_roll);

	_matrix matrix;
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

	matrix.m[3][0] = origin.x;
	matrix.m[3][1] = origin.y;
	matrix.m[3][2] = origin.z;
	matrix.m[3][3] = 1.f;

	return matrix;
}


uengine::fvector2d uengine::m_engine::world_to_screen(uengine::fvector world_location) {
	D3DMATRIX rotation_matrix = uengine::to_rotation_matrix5(uengine::camera.rotation);

	auto& axis_x = rotation_matrix.m[0];
	auto& axis_y = rotation_matrix.m[1];
	auto& axis_z = rotation_matrix.m[2];

	uengine::fvector delta = world_location - uengine::camera.location;

	auto transformed_x = delta.dot(uengine::fvector(axis_y[0], axis_y[1], axis_y[2]));
	auto transformed_y = delta.dot(uengine::fvector(axis_z[0], axis_z[1], axis_z[2]));
	auto transformed_z = max(delta.dot(uengine::fvector(axis_x[0], axis_x[1], axis_x[2])), 1.0f);

	float fov_rad = uengine::camera.field_of_view * std::numbers::pi / 180.0f;
	float fov_tan = tanf(fov_rad / 2.0f);

	float screen_x = variables_m.screen_m.screen_center_w + (transformed_x / fov_tan) * variables_m.screen_m.screen_center_w / transformed_z;
	float screen_y = variables_m.screen_m.screen_center_h - (transformed_y / fov_tan) * variables_m.screen_m.screen_center_w / transformed_z;

	return uengine::fvector2d(screen_x, screen_y);
}

//auto uengine::m_engine::world_to_screen(uengine::fvector world_location) -> uengine::fvector2d
//{
//	
//	ADVANCED_PRINT();
//	if (world_location.x == 0)
//		return uengine::fvector2d(0, 0);
//
//	uengine::fmatrix tempMatrix = to_rotation_matrix2(uengine::camera.rotation);
//	uengine::fvector vAxisX = uengine::fvector(tempMatrix.m[0][0], tempMatrix.m[0][1], tempMatrix.m[0][2]);
//	uengine::fvector vAxisY = uengine::fvector(tempMatrix.m[1][0], tempMatrix.m[1][1], tempMatrix.m[1][2]);
//	uengine::fvector vAxisZ = uengine::fvector(tempMatrix.m[2][0], tempMatrix.m[2][1], tempMatrix.m[2][2]);
//
//	uengine::fvector vDelta = world_location - uengine::camera.location;
//	uengine::fvector vTransformed = uengine::fvector(vDelta.dot(vAxisY), vDelta.dot(vAxisZ), vDelta.dot(vAxisX));
//
//	if (vTransformed.z < 1.f)
//		vTransformed.z = 1.f;
//
//	return uengine::fvector2d(
//		(variables_m.screen_m.screen_center_w) + vTransformed.x * (((variables_m.screen_m.screen_center_w) / tanf(uengine::camera.field_of_view * (float)M_PI / 360.f))) / vTransformed.z, (variables_m.screen_m.screen_center_h) - vTransformed.y * (((variables_m.screen_m.screen_center_w) / tanf(uengine::camera.field_of_view * (float)M_PI / 360.f))) / vTransformed.z);
//}

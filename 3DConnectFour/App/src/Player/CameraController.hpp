# pragma once
# include <Siv3D.hpp>
# include"../Core/Config.hpp"
# include "PlayerInput.hpp"

class CameraController
{
private:
	BasicCamera3D& m_cam;
	Vec3 m_eye;
	double m_yaw;
	double m_pitch;
	static constexpr double PitchLimit{ 80_deg };

public:
	explicit CameraController(BasicCamera3D& cam);
	void update(double deltaTime);
};

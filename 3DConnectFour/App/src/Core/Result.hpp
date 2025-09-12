#pragma once
# include <Siv3D.hpp>
# include "Config.hpp"


class Result
{
private:

public:
	Result();
	void update(SceneID& current) ;
	void draw() const ;
};

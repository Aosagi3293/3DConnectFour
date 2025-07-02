# include <Siv3D.hpp> // Siv3D v0.6.15

void Main()
{
	while (System::Update())
	{
		Circle(10, 10, 50).draw();
	}
}

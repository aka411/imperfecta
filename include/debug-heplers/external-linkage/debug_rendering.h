#pragma once



extern "C"
{

	typedef void (*DrawVector2D_Callback)(const float xStart, const float yStart, const float xEnd, const float yEnd);
	typedef void (*DrawPoint2D_Callback)(const float xPoint, const float yPoint,const float size);

	void imperfecta_registerDrawVector2DMethod(DrawVector2D_Callback callback);
	void imperfecta_registerDrawPoint2DMethod(DrawPoint2D_Callback callback);



}

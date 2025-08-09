#include "DrawShape.h"
const TGAColor white = TGAColor(255, 255, 255, 255);//白色
const TGAColor red = TGAColor(255, 0, 0, 255);//红色
const TGAColor green = TGAColor(0, 255, 0, 255);//红色
/// <summary>
/// 以X为插值画线,X0一定小于X1
/// </summary>
void LineX(int x0, int y0, int x1, int y1, TGAImage& img, const TGAColor& color)
{
	float slope = abs(y1 - y0) /(float) abs(x1 - x0);
	float slopeAccount = 0;
	int y = y0;
	for (int x = x0; x <= x1; x++)
	{
		slopeAccount += slope;
		if (slopeAccount > 0.5f)
		{
			y += (y0 < y1 ? 1 : -1);
			slopeAccount -= 1;
		}
		img.set(x, y, color);
	}
}
/// <summary>
/// 以Y为插值画线,y0一定小于y1
/// </summary>
void LineY(int x0, int y0, int x1, int y1, TGAImage& img, const TGAColor& color)
{
	float slope =   abs(x1 - x0)/(float)abs(y1 - y0);
	float slopeAccount = 0;
	int x = x0;
	for (int y = y0; y <= y1; y++)
	{
		slopeAccount += slope;
		if (slopeAccount > 0.5f)
		{
			x += (x0 < x1? 1 : -1);
			slopeAccount -= 1;
		}
		img.set(x, y, color);
	}
}
//X0Y0始终设置为起始点
void DrawLine(int x0, int y0, int x1, int y1, TGAImage& img, const TGAColor& color)
{
	int dx = abs(x0 - x1);
	int dy = abs(y0 - y1);
	if (dx >= dy)
	{
		if (x0 < x1)
		{
			LineX(x0, y0, x1, y1, img, color);
		}
		else
		{
			LineX(x1, y1, x0, y0, img, color);
		}
	}
	else
	{
		if (y0 < y1)
		{
			LineY(x0, y0, x1, y1, img, color);
		}
		else
		{
			LineY(x1, y1, x0, y0, img, color);
		}

	}
}
void DrawHollowTriangle(Vec2i t0, Vec2i t1, Vec2i t2, TGAImage& image, const TGAColor& color)
{
	if (t0.y > t1.y)
		std::swap(t0, t1);
	if (t0.y > t2.y)
		std::swap(t0, t2);
	if (t1.y > t2.y)
		std::swap(t1, t2);
	DrawLine(t0.x, t0.y, t1.x, t1.y, image, green);
	DrawLine(t1.x, t1.y, t2.x, t2.y, image, green);
	DrawLine(t2.x, t2.y, t0.x, t0.y, image, red);
}

void DrawSweepTriangle(Vec2i t0, Vec2i t1, Vec2i t2, TGAImage& image, const TGAColor& color)
{
	if (t0.y > t1.y)
		std::swap(t0, t1);
	if (t0.y > t2.y)
		std::swap(t0, t2);
	if (t1.y > t2.y)
		std::swap(t1, t2);
	int total_height = t2.y - t0.y;

	//下半部分
	for (int y = t0.y; y <= t1.y; y++)
	{
		int segment_height = t1.y - t0.y + 1;
		float alpha = static_cast<float>(y - t0.y) / total_height;
		float beta = static_cast<float>(y - t0.y) / segment_height;
		Vec2i A = t0 + (t2 - t0) * alpha;
		Vec2i B = t0 + (t1 - t0) * beta;
		if (A.x > B.x) std::swap(A, B);
		for (int j = A.x; j <= B.x; j++) {//绘制从A点到B点的水平直线
			image.set(j, y, color);
		}
	}
	//上半部分
	for (int y = t1.y; y <= t2.y; y++)
	{
		int segment_height = t2.y - t1.y + 1;
		float alpha = static_cast<float>(y - t0.y) / total_height;
		float beta = static_cast<float>(y - t1.y) / segment_height;
		Vec2i A = t0 + (t2 - t0) * alpha;
		Vec2i B = t1 + (t2 - t1) * beta;
		if (A.x > B.x) std::swap(A, B);
		for (int j = A.x; j <= B.x; j++) {//绘制从A点到B点的水平直线
			image.set(j, y, color);
		}
	}
}

Vec3f GetBarycentric(Vec2i* pts, Vec2i P)
{
	int xa = pts[0].x;
	int ya = pts[0].y;
	int xb = pts[1].x;
	int yb = pts[1].y;
	int xc = pts[2].x;
	int yc = pts[2].y;
	int x = P.x;
	int y = P.y;

	float gamma = static_cast<float>((ya - yb) * x + (xb - xa) * y + xa * yb - xb * ya) / static_cast<float>((ya - yb) * xc + (xb - xa) * yc + xa * yb - xb * ya);
	float beta = static_cast<float>((ya - yc) * x + (xc - xa) * y + xa * yc - xc * ya) / static_cast<float>((ya - yc) * xb + (xc - xa) * yb + xa * yc - xc * ya);
	float alpha = 1 - gamma - beta;

	return Vec3f(alpha, beta, gamma);
}
void BoundTriangle(Vec2i* pts, TGAImage& image, const TGAColor& color)
{
	Vec2i bboxMin(image.get_width() - 1, image.get_height() - 1);
	Vec2i bboxMax(0, 0);

	bboxMin.x = std::min({ bboxMin.x, pts[0].x, pts[1].x, pts[2].x });//计算三角形的包围盒
	bboxMin.y = std::min({ bboxMin.y, pts[0].y, pts[1].y, pts[2].y });
	bboxMax.x = std::max({ bboxMax.x, pts[0].x, pts[1].x, pts[2].x });
	bboxMax.y = std::max({ bboxMax.y, pts[0].y, pts[1].y, pts[2].y });

	//遍历包围盒内的所有像素，根据重心坐标判断是否在三角形内部，如果在，就绘制这个像素，否则就忽略它
	for (int i = bboxMin.x; i <= bboxMax.x; i++)
	{
		for (int j = bboxMin.y; j <= bboxMax.y; j++)
		{
			Vec2i P(i, j);
			Vec3f baryCoord = GetBarycentric(pts, P);
			if (baryCoord.x < -0.1 || baryCoord.y < -0.1 || baryCoord.z < -0.1)
				continue;
			image.set(P.x, P.y, color);
		}
	}
}
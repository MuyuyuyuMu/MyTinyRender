#pragma once
#include "tgaimage.h"
#include "Geometry.h"
void LineX(int x0, int y0, int x1, int y1, TGAImage& img, const TGAColor& color);
void LineY(int x0, int y0, int x1, int y1, TGAImage& img, const TGAColor& color);
void DrawLine(int x0, int y0, int x1, int y1, TGAImage& img, const TGAColor& color);
void DrawHollowTriangle(Vec2i t0, Vec2i t1, Vec2i t2, TGAImage& image, const TGAColor& color);
void DrawSweepTriangle(Vec2i t0, Vec2i t1, Vec2i t2, TGAImage& image, const TGAColor& color);
Vec3f GetBarycentric(Vec2i* pts, Vec2i P);
void BoundTriangle(Vec2i* pts, TGAImage& image, const TGAColor& color);
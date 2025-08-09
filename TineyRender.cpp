#include "tgaimage.h"
#include "DrawShape.h"
#include "Model.h"
#include "Geometry.h"
const TGAColor white = TGAColor(255, 255, 255, 255);//白色
const TGAColor red = TGAColor(255, 0, 0, 255);//红色
const TGAColor green = TGAColor(0, 255, 0, 255);//红色
int main(int argc, char** argv) {
    Model* model;
    int height = 200;
    int width = 200;
    if (2 == argc) {
        model = new Model(argv[1]);
    }
    else {
        model = new Model("african_head.obj");
    }

    TGAImage image(height,width , TGAImage::RGB);







        Vec3f light_dir(0, 0, -1);
    for (int i = 0; i < model->nfaces(); i++)
    {
        std::vector<int> face = model->face(i);//获取模型的第i个面片
        Vec2i screenCoords[3];//存贮第i个面片三个顶点的屏幕坐标
        Vec3f worldCoords[3];//存储第I个面片三个顶点的世界坐标
        for (int j = 0; j < 3; j++)
        {
            worldCoords[j] = model->vert(face[j]);
            screenCoords[j] = Vec2i((worldCoords[j].x + 1.) * width / 2., (worldCoords[j].y + 1.) * height / 2.);//转换为屏幕坐标
        }

        Vec3f normal = (worldCoords[2] - worldCoords[0]) ^ (worldCoords[1] - worldCoords[0]);//计算三角形法线
        normal.normalize();
        float intensity = normal * light_dir;
        if (intensity > 0)
            BoundTriangle(screenCoords, image, TGAColor(intensity * 255, intensity * 255, intensity * 255, 255));
    }









    image.flip_vertically();
    image.write_tga_file("output.tga");
    return 0;
}
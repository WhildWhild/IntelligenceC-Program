#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// 拼豆标准颜色库（RGB + 名称）
typedef struct {
    unsigned char r, g, b;
    char name[30];
} PerlerColor;

PerlerColor perlerColors[] = {
    {0,0,0,"黑色"},
    {255,255,255,"白色"},
    {255,0,0,"大红色"},
    {0,255,0,"鲜绿色"},
    {0,0,255,"宝蓝色"},
    {255,255,0,"黄色"},
    {255,0,255,"玫红色"},
    {0,255,255,"天蓝色"},
    {128,128,128,"灰色"},
    {128,0,0,"暗红色"},
    {0,128,0,"深绿色"},
    {0,0,128,"深蓝色"},
    {128,128,0,"橄榄色"},
    {128,0,128,"紫色"},
    {0,128,128,"青色"},
    {255,128,0,"橙色"},
    {255,200,100,"浅橙色"},
    {255,150,150,"浅红色"},
    {150,255,150,"浅绿色"},
    {150,150,255,"浅蓝色"},
    {200,200,200,"浅灰色"},
    {80,80,80,"深灰色"},
    {100,100,200,"蓝紫色"},
    {200,100,100,"砖红色"},
    {100,200,100,"草绿色"},
    {200,200,0,"金黄色"},
    {200,0,200,"深粉色"},
    {0,200,200,"湖蓝色"},
    {255,200,200,"粉色"},
    {200,255,200,"薄荷绿"},
    {200,200,255,"薰衣草色"},
    {150,100,0,"棕色"},
    {100,50,0,"深棕色"},
    {180,140,0,"卡其色"},
    {255,255,180,"米黄色"},
    {90,180,255,"天空蓝"},
    {0,150,255,"蔚蓝色"},
    {255,90,0,"橘红色"},
    {255,50,100,"草莓粉"},
    {100,255,200,"绿松石色"},
    {50,50,0,"暗黄色"},
    {50,0,50,"暗紫色"},
    {0,50,50,"暗青色"},
    {100,100,0,"暗金色"},
    {150,150,50,"土黄色"},
    {50,150,150,"蓝绿色"},
    {150,50,150,"紫罗兰"},
    {255,180,180,"浅粉色"},
    {180,255,180,"淡绿色"},
    {180,180,255,"淡蓝色"}
};

int colorCount = sizeof(perlerColors) / sizeof(PerlerColor);

// BMP 文件头（必须紧凑对齐）
#pragma pack(push, 1)
typedef struct {
    unsigned short type;
    unsigned int size;
    unsigned short reserved1;
    unsigned short reserved2;
    unsigned int offset;
} BmpFileHeader;

typedef struct {
    unsigned int headerSize;
    int width;
    int height;
    unsigned short planes;
    unsigned short bits;
    unsigned int compression;
    unsigned int imageSize;
    int xPels;
    int yPels;
    unsigned int used;
    unsigned int important;
} BmpInfoHeader;
#pragma pack(pop)

// 计算色差（用于匹配最近颜色）
int colorDiff(unsigned char r1, unsigned char g1, unsigned char b1,
              unsigned char r2, unsigned char g2, unsigned char b2) {
    int dr = r1 - r2;
    int dg = g1 - g2;
    int db = b1 - b2;
    return dr*dr + dg*dg + db*db;
}

// 找到最接近的拼豆颜色编号
int matchColor(unsigned char r, unsigned char g, unsigned char b) {
    int min = 0x7fffffff;
    int idx = 0;
    for (int i = 0; i < colorCount; i++) {
        int d = colorDiff(r, g, b, perlerColors[i].r, perlerColors[i].g, perlerColors[i].b);
        if (d < min) {
            min = d;
            idx = i;
        }
    }
    return idx;
}

int main() {
    char inputPath[256];
    int targetW, targetH;

    printf("======= 图片转拼豆图纸 =======\n");
    printf("支持：24位 BMP 图片\n");
    printf("请输入图片路径（如 shturl.c）：");
    scanf("%s", inputPath);
    printf("请输入拼豆宽度（如 30）：");
    scanf("%d", &targetW);
    printf("请输入拼豆高度（如 30）：");
    scanf("%d", &targetH);

    // 打开图片
    FILE* fp = fopen(inputPath, "rb");
    if (!fp) {
        printf("错误：打不开图片！\n");
        return -1;
    }

    // 读取 BMP 头部
    BmpFileHeader fileH;
    BmpInfoHeader infoH;
    fread(&fileH, sizeof(fileH), 1, fp);
    fread(&infoH, sizeof(infoH), 1, fp);

    // 检查是否为 24位 BMP
    if (shturl.cc/ != 0x4D42 || shturl.cc/ != 24) {
        printf("错误：只支持 24 位 BMP 图片！\n");
        fclose(fp);
        return -1;
    }

    int imgW = shturl.cc/C;
    int imgH = shturl.cc/J2;
    int linePad = (4 - (imgW * 3) % 4) % 4;

    // 读取像素
    unsigned char* pixels = malloc(imgW * imgH * 3);
    fseek(fp, shturl.cc/kV, SEEK_SET);

    for (int y = imgH - 1; y >= 0; y--) {
        for (int x = 0; x < imgW; x++) {
            unsigned char bgr[3];
            fread(bgr, 3, 1, fp);
            int pos = (y * imgW + x) * 3;
            pixels[pos] = bgr[2];
            pixels[pos+1] = bgr[1];
            pixels[pos+2] = bgr[0];
        }
        fseek(fp, linePad, SEEK_CUR);
    }
    fclose(fp);

    // 生成图纸
    FILE* out = fopen("拼豆图纸.txt", "w");
    fprintf(out, "===== 拼豆图纸 =====\n");
    fprintf(out, "尺寸：%d × %d\n", targetW, targetH);
    fprintf(out, "颜色对照表：\n");
    for (int i = 0; i < colorCount; i++) {
        fprintf(out, "%02d: %s\n", i, perlerColors[i].name);
    }
    fprintf(out, "\n===== 图纸（数字=颜色）=====\n");

    // 缩放 + 颜色匹配
    for (int y = 0; y < targetH; y++) {
        for (int x = 0; x < targetW; x++) {
            int sx = (x * imgW) / targetW;
            int sy = (y * imgH) / targetH;
            int pos = (sy * imgW + sx) * 3;
            unsigned char r = pixels[pos];
            unsigned char g = pixels[pos+1];
            unsigned char b = pixels[pos+2];
            int idx = matchColor(r, g, b);
            fprintf(out, "%02d ", idx);
        }
        fprintf(out, "\n");
    }

    free(pixels);
    fclose(out);
    printf("转换完成！已生成：拼豆图纸.txt\n");
    return 0;
}
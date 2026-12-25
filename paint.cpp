#include "picture.h"
#include "helper.h"
#include "raylib.h"
#include <iostream>
#include<fstream>
#include<cstdio>
using namespace std;
struct colour{
    unsigned char r;
    unsigned char g;
    unsigned char b;
};
colour red = { 255,0,0 };
colour black = { 0,0,0 };
colour grey = { 128,128,128 };
colour brown = { 128,83,47 };
colour skin = { 216,180,120 };
colour color;
Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.
void loadbmp(Picture& img,char arr[]) {
    ifstream in(arr,ios::binary);
    if (!in) {
        cout << "File not opening";
        return;
    }
    char data_header[54];
    char padding[] = { 0,0,0 };
    int R, C, pixel_offset;
    int  row_padding = 0;
    int r, c;
    in.read(data_header, 54);
    if (in.gcount() < 54) {
        cout << "header could not be read" << endl;
        return ;
    }
    if (data_header[0] != 'B' || data_header[1] != 'M') {
        cout << "This is not a BMP file" << endl;
        return ;
    }
    if (data_header[28] != 24) {
        cout << "Only 24-bit BMP files are supported" << endl;
        return ;
    }
    C = *((int*)&data_header[18]);;
    R = *((int*)&data_header[22]);;
    pixel_offset = *((int*)&data_header[10]);
    if ((C * 3) % 4 != 0) {
        row_padding = 4 - ((C * 3) % 4);
    }
    char* data;
    data = new char[R * (3 * C + row_padding)];
    int bytes = R * (3 * C + row_padding);
    in.seekg(pixel_offset);
    in.read(data, bytes);
    bytes = in.gcount();
    if (bytes != R * (3 * C + row_padding)) {
        cout << "error reading pixel data complete!" << bytes << "   " << R * (3 * C + row_padding) << endl;
        delete[] data;
        return;
    }
    r = 0;
    while(r < R) {
        c = 0;
         while (c < C and c<700) {
            img.pic[R-r][c][2] = data[(r * ((3 * C) + row_padding)) + (3 * c)];
            img.pic[R-r][c][1] = data[(r * ((3 * C) + row_padding)) + (3 * c) + 1];
            img.pic[R-r][c][0] = data[(r * ((3 * C) + row_padding)) + (3 * c) + 2];
            c++;
         }
         r++;
    }
    delete[] data;
    in.close();

}
void tint(Picture&img,unsigned char red, unsigned char g, unsigned char b) {
    int r = 0;
    int c = 0;
    while (r < 600) {
        c = 0;
        while (c < 700) {
            int R = img.pic[r][c][0] + red;
            int G = img.pic[r][c][1] + g;
            int B = img.pic[r][c][2] + b;
            if (R > 255)
                R = 255;
            if (G > 255)
                G = 255;
            if (B > 255)
                B = 255;
            img.pic[r][c][0] = R;
            img.pic[r][c][1] = G;
            img.pic[r][c][2] = B;
            c++;
        }
        r++;
    }
}
void gray(Picture& img) {
    int gray;
    int red;
    int blue;
    int green;
    int r = 0;
    int c = 0;
    while (r < 600) {
        c = 0;
        while (c < 700) {
            red = img.pic[r][c][0];
            green = img.pic[r][c][1];
            blue = img.pic[r][c][2];
            gray = (red + green + blue) / 3;
            if (gray > 255) {
                gray = 255;
            }
            img.pic[r][c][0] = gray;
            img.pic[r][c][1] = gray;
            img.pic[r][c][2] = gray;
            c++;
        }
        r++;
    }

}
void reded(Picture& img) {
    int r = 0;
    int c = 0;
    while (r < 600) {
        c = 0;
        while (c < 700) {
            int g=img.pic[r][c][1];
            int b = img.pic[r][c][2];
            img.pic[r][c][0] = 255;
            img.pic[r][c][1] = g/3 ;
            img.pic[r][c][2] =b/3 ;
            c++;
        }
        r++;
    }
}
void border(Picture& img, int num,colour color) {
    int r = 0;
    int c = 0;
    while (r < num) {
        c = 0;
        while (c < 700) {
            img.pic[r][c][0] = color.r;
            img.pic[r][c][1] = color.g;
            img.pic[r][c][2] = color.b;
            c++;
        }
        r++;
    }
    r = 0;
    c = 0;
    while (r < 600) {
        c = 0;
        while (c < num) {
            img.pic[r][c][0] = color.r;
            img.pic[r][c][1] = color.g;
            img.pic[r][c][2] = color.b;
            c++;
        }
        r++;
    }
    r = 600 - num;
    c = 0;
    while (r < 600) {
        c = 0;
        while (c < 700) {
            img.pic[r][c][0] = color.r;
            img.pic[r][c][1] = color.g;
            img.pic[r][c][2] = color.b;
            c++;
        }
        r++;
    }
    r = 0;
    c = 700 - num;
    while (r < 600) {
        c = 700 - num;
        while (c < 700) {
            img.pic[r][c][0] = color.r;
            img.pic[r][c][1] = color.g;
            img.pic[r][c][2] = color.b;
            c++;
        }
        r++;
    }
}
void mirror(Picture& img) {
    int r = 0;
    int c = 0;
    int C = 700;
    unsigned char pics[600][700][3];
    while (r < 600) {
        c = 0;
        while (c < 700) {
            pics[r][c][0] = img.pic[r][c][0];
            pics[r][c][1] = img.pic[r][c][1];
            pics[r][c][2] = img.pic[r][c][2];
            c++;
        }
        r++;
    }
    r = 0;
    c = 0;
    while (r < 600) {
        c = 0;
        
        while (c < 700) {
            img.pic[r][c][0] = pics[r][C - c][0];
            img.pic[r][c][1] = pics[r][C - c][1];
            img.pic[r][c][2] = pics[r][C - c][2];
            c++;
        }
        r++;
    }
}
void button(Picture& img, int rows, int cols, int R, int C,unsigned char r, unsigned char g,unsigned char b) {
    int colorg = cols;
    while (rows < R) {
        cols = colorg;
        while(cols < C) {
            img.pic[rows][cols][0] = r;
            img.pic[rows][cols][1] = g;
            img.pic[rows][cols][2] = b;
            cols++;
        }
        rows++;
    }
}
void circle(Picture& img, int col, int row, int radius, colour color) {
    int y = row - radius;
    while (y <= row + radius) {
        int x = col - radius;

        while (x <= col + radius) {
            int distance = (x - col) * (x - col) + (y - row) * (y - row);
            if (distance <= radius * radius) {
                    img.pic[y][x][0] = color.r;
                    img.pic[y][x][1] = color.g;
                    img.pic[y][x][2] = color.b;
                
            }
            x++;
        }
        y++;
    }
}
void arc(Picture& img, int col, int row, int radius, colour color) {
    int y = (row - radius);
    while (y <= row) {
        int x = col - radius;
        while (x <= (col + radius)) {
            int distance = (x - col) * (x - col) + (y - row) * (y - row);
            if (distance <= radius * radius and distance >= (radius - 3) * (radius - 3)) {
                img.pic[y][x][0] = color.r;
                img.pic[y][x][1] = color.g;
                img.pic[y][x][2] = color.b;

            }
            x++;
        }
        y++;
    }
}
void arcu(Picture& img, int col, int row, int radius, colour color) {
    int y = row ;
    while (y <= row+radius) {
        int x = col - radius;
        while (x <= (col + radius)) {
            int distance = (x - col) * (x - col) + (y - row) * (y - row);
            if (distance <= radius * radius and distance >= (radius - 3) * (radius - 3)) {
                img.pic[y][x][0] = color.r;
                img.pic[y][x][1] = color.g;
                img.pic[y][x][2] = color.b;

            }
            x++;
        }
        y++;
    }
}

void triangle(Picture& img,int rows,int cols,int len,colour color) {
    int orgl = len - 1;
    int num = 0;
    int y = cols;
    int x = rows - orgl;
    while (rows > x) {
        cols = y + num;
        while (cols < (y + len - num)) {
            img.pic[rows][cols][0] = color.r;
            img.pic[rows][cols][1] = color.g;
            img.pic[rows][cols][2] = color.b;
            cols++;
        }
        rows--;
        num++;
    }
}
void line(Picture& img, int rows, int cols, int lenc,int lenr, colour color) {
    int col = cols;
    int row = rows;
    while (rows < (row + lenr)) {
        cols = col;
        while (cols < (col + lenc)) {
            img.pic[rows][cols][0] = color.r;
            img.pic[rows][cols][1] = color.g;
            img.pic[rows][cols][2] = color.b;
            cols++;
        }
        rows++;
    }
}
void scale(Picture& img) {
    unsigned char pic[600][700][3];
    int rows = 0;
    int cols = 0;
    while (rows < 600) {
        cols = 0;
        while (cols < 700) {
            pic[rows][cols][0] = img.pic[rows][cols][0];
            pic[rows][cols][1] = img.pic[rows][cols][1];
            pic[rows][cols][2] = img.pic[rows][cols][2];
            cols++;
        }
        rows++;
    }
    rows = 0;
    cols = 0;
    int r = 0;
    int c = 0;
    int numc = 1;
    int numr = 1;
    while (rows < 600) {
        cols = 0;
        c = 0;
        numc = 1;
        while (cols < 700) {
            img.pic[rows][cols][0] = pic[r][c][0];
            img.pic[rows][cols][1] = pic[r][c][1];
            img.pic[rows][cols][2] = pic[r][c][2];
            cols++;
            numc++;
            if (numc > 2) {
                numc = 1;
                c++;
            }
        }
        rows++;
        numr++;
        if (numr > 2) {
            numr = 1;
            r++;
        }
    }
}
void horizontalstrecth(Picture& img) {
    unsigned char pic[600][700][3];
    int rows = 0;
    int cols = 0;
    while (rows < 600) {
        cols = 0;
        while (cols < 700) {
            pic[rows][cols][0] = img.pic[rows][cols][0];
            pic[rows][cols][1] = img.pic[rows][cols][1];
            pic[rows][cols][2] = img.pic[rows][cols][2];
            cols++;
        }
        rows++;
    }
    rows = 0;
    cols = 0;
    int r = 0;
    int c = 0;
    int numc = 1;
    while (rows < 600) {
        cols = 0;
        c = 0;
        numc = 1;
        while (cols < 700) {
            img.pic[rows][cols][0] = pic[rows][c][0];
            img.pic[rows][cols][1] = pic[rows][c][1];
            img.pic[rows][cols][2] = pic[rows][c][2];
            cols++;
            numc++;
            if (numc > 2) {
                numc = 1;
                c++;
            }
        }
        rows++;
    }
}
void verticalstrecth(Picture& img) {
    unsigned char pic[600][700][3];
    int rows = 0;
    int cols = 0;
    while (rows < 600) {
        cols = 0;
        while (cols < 700) {
            pic[rows][cols][0] = img.pic[rows][cols][0];
            pic[rows][cols][1] = img.pic[rows][cols][1];
            pic[rows][cols][2] = img.pic[rows][cols][2];
            cols++;
        }
        rows++;
    }
    rows = 0;
    cols = 0;
    int r = 0;
    int c = 0;
    int numr = 1;
    while (rows < 600) {
        cols = 0;
        while (cols < 700) {
            img.pic[rows][cols][0] = pic[r][cols][0];
            img.pic[rows][cols][1] = pic[r][cols][1];
            img.pic[rows][cols][2] = pic[r][cols][2];
            cols++;
        }
        rows++;
        numr++;
        if (numr > 2) {
            numr = 1;
            r++;
        }
    }
}
void crop(Picture& img, int rows, int cols, int R, int C) {
    unsigned char pic[600][700][3];
    int colorg = cols;
    int row = 0;
    int col = 0;
    while (rows < R) {
        cols = colorg;
        col = 0;
        while (cols < C) {
            pic[row][col][0] = img.pic[rows][cols][0];
            pic[row][col][1] = img.pic[rows][cols][1];
            pic[row][col][2] = img.pic[rows][cols][2];
            cols++;
            col++;
        }
        rows++;
        row++;
    }
    rows = 0;
    cols = 0;
    while (rows < 600) {
        cols = 0;
        while (cols < 700) {
            img.pic[rows][cols][0] = 210;
            img.pic[rows][cols][1] = 210;
            img.pic[rows][cols][2] = 210;
            cols++;
        }
        rows++;
    }
    rows = 0;
    cols = 0;
    while (rows < row) {
        cols = 0;
        while (cols < col) {
            img.pic[rows][cols][0] = pic[rows][cols][0];
            img.pic[rows][cols][1] = pic[rows][cols][1];
            img.pic[rows][cols][2] = pic[rows][cols][2];
            cols++;
        }
        rows++;
    }
}
int main() {
    img.W = 800;
    img.H = 600;
    char bmp[20];
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] = 210;
            img.pic[y][x][1] = 210;
            img.pic[y][x][2] = 210;
            x++;
        }
        y++;
    }
    button(img,10,710,40,740,255,0,0);
    button(img, 0, 700, 600, 702, 128, 128, 128);
    button(img,10, 755, 40, 785, 0, 0, 0);
    button(img,50, 755, 80, 785, 255, 255, 0);
    button(img,50, 710, 80, 740, 0, 0, 255);
    button(img,90, 710, 120, 740, 255, 165, 0);
    button(img,90, 755, 120, 785, 0, 255, 0);
    button(img,145, 710, 175, 740, 0, 255, 0);
    button(img,145, 755, 175, 785, 0, 0, 255);
    button(img,137,700,139,800,128,128,128);
    button(img,185, 710, 215, 790, 128, 128, 128);
    button(img,225, 710, 255, 790, 255, 0, 0);
    button(img,265, 700, 267, 800, 128, 128, 128);
    int r = 280;
    int c = 710;
    while (r < 320) {
        c = 710;
        while (c < 750) {
            if ((r == 280 or r == 281) or (r == 318 or r == 319) or (c == 710 or c == 711) or (c == 748 or c == 749)) {
                img.pic[r][c][0] = 0;
                img.pic[r][c][1] = 0;
                img.pic[r][c][2] = 0;
                
            }
            c++;
        }
        r++;
    }
    r = 285;
    c = 715;
    while (r <= 315) {
        c = 715;
        while (c <= 745) {
            if ((r >= 285 and r<=288) or (r >= 312 and r <= 315) or (c >= 715 and c <= 718) or (c >= 742 and c <= 745)) {
                img.pic[r][c][0] = 0;
                img.pic[r][c][1] = 0;
                img.pic[r][c][2] = 0;

            }
            c++;
        }
        r++;
    }
    button(img, 280, 760, 299, 790, 255, 0, 0);
    button(img, 301, 760, 320, 790, 0, 0, 0);
    button(img, 330, 700, 332, 800, 128, 128, 128);
    button(img, 345, 710, 375, 750, 0, 0, 0);
    circle(img, 775, 360, 15, black);
     r = 390;
     c = 755;
    while (r < 420) {
        c = 755;
        while (c < 795) {
            if ((r == 391 or r == 392) or (r == 418 or r == 419) or (c == 755 or c == 756) or (c == 793 or c == 794)) {
                img.pic[r][c][0] = 0;
                img.pic[r][c][1] = 0;
                img.pic[r][c][2] = 0;

            }
            c++;
        }
        r++;
    }
    arc(img, 775, 410, 15, black);
    r = 430;
    c = 710;
    while (r < 460) {
        c = 710;
        while (c < 750) {
            if ((r == 431 or r == 430) or (r == 458 or r == 459) or (c == 710 or c == 711) or (c == 748 or c == 749)) {
                img.pic[r][c][0] = 0;
                img.pic[r][c][1] = 0;
                img.pic[r][c][2] = 0;

            }
            c++;
        }
        r++;
    }
    r = 430;
    c = 760;
    while (r < 460) {
        c = 760;
        while (c < 790) {
            if ((r == 431 or r == 430) or (r == 458 or r == 459) or (c == 760 or c == 761) or (c == 788 or c == 789)) {
                img.pic[r][c][0] = 0;
                img.pic[r][c][1] = 0;
                img.pic[r][c][2] = 0;

            }
            c++;
        }
        r++;
    }
    arcu(img, 730, 437, 15, black);
    triangle(img, 410, 710, 40, black);
    line(img, 435, 772,03,21, black);
    line(img, 470, 700, 100, 2, grey);
    r = 480;
    c = 710;
    while (r < 540) {
        c = 710;
        while (c < 750) {
            if ((r == 481 or r == 480) or (r == 538 or r == 539) or (c == 710 or c == 711) or (c == 748 or c == 749)) {
                img.pic[r][c][0] = 0;
                img.pic[r][c][1] = 0;
                img.pic[r][c][2] = 0;

            }
            c++;
        }
        r++;
    }
    button(img, 500, 715, 535, 745, 0, 0, 0);
    line(img, 507, 723,3,20 ,grey);
    line(img, 507, 733, 3, 20, grey);
    line(img, 495, 718, 24,3 , black);
    button(img, 490, 723, 495, 736, 0, 0, 0);
    cout << "Hold left mouse: paint | Click: print position | Q: quit\n";
    bool borded = false;
    int bordernum = 5;
    colour borderc;
    bool text = false;
    char texts[50];
    Position post;
    Position rect;
    bool drawing = false;
    bool rectangle=false;
    int rectrow = 30;
    int rectcol = 50;
    bool circleb = false;
    Position circlep;
    int radius = 30;
    Position trianglep;
    int lengtht = 70;
    bool triangleb=false;
    bool arcb = false;
    Position arcp;
    bool arcub = false;
    Position arcup;
    bool lineb = false;
    Position linep;
    int liner = 30;
    int linec = 2;
    bool draw = true;
    bool cropb=false;
    Position end = { 0,0 };
    Position start = { 0,0 };
    bool startb=false;
    bool endb=false;
    int endx;
    while (display(img, 60)) {
        
        // is_key_pressed: true only ONCE per key pre
        if (is_key_pressed('B')) {
            borded = false;
            cout << "Enter the Name of the bmp file: ";
            cin >> bmp;
            loadbmp(img, bmp);
        }
        if (is_key_pressed('T')) {
            text = true;
            cout << "Enter the text to add: ";
            cin >> texts;
        }
        if (text == true and is_mouse_left_pressed()) {
            post = get_mouse_pos();
            if (post.x < 700 && post.x >= 0 && post.y >= 0 && post.y < 600) {
                Image textImage = ImageText(texts, 30, BLACK);
                int y = 0;
                while (y < textImage.height) {
                    int x = 0;
                    while (x < textImage.width) {
                        int px = post.x + x;
                        int py = post.y + y;
                        if (px < 700 && py < 600) {
                            colour pixel;
                            Color c = GetImageColor(textImage, x, y);
                            pixel.r = c.r;
                            pixel.g = c.g;
                            pixel.b = c.b;
                            if (c.a>0) {
                                img.pic[py][px][0] = pixel.r;
                                img.pic[py][px][1] = pixel.g;
                                img.pic[py][px][2] = pixel.b;
                            }
                        }
                        x++;
                    }
                    y++;
                }
                UnloadImage(textImage);
            }
            text = false;
        }
        if (is_key_pressed('M')) {
            mirror(img);
        }
        if (is_key_pressed('F')) {
            border(img,35,skin);
            border(img, 25, brown);
            border(img, 12, skin);
            border(img, 8, brown);
        }
        if (is_key_pressed('S')) {
            scale(img);
        }
        if (is_key_pressed('H')) {
            horizontalstrecth(img);
        }
        if (is_key_pressed('V')) {
            verticalstrecth(img);
        }
        if (is_key_pressed('C')) {
            draw = false;
            cropb = true;
            startb = true;
        }
        if (startb == true and cropb==true) {
            if (is_key_pressed(262)) {
                start.x += 30;
                
                if (start.x > 700) {
                    start.x = 700;
                }
                circle(img, start.x, start.y+5, 3, grey);
            }
            if (is_key_pressed(264)) {
                start.y+=30;
                if (start.y > 600) {
                    start.y= 600;
                }
                circle(img, start.x, start.y+5, 3, grey);
            }
            if (is_key_pressed(257)) {
                circle(img, start.x, start.y, 3, red);
                startb = false;
                endb = true;
                end = start;
            }
        }
        if (endb == true and cropb == true) {
            if (is_key_pressed(262)) {
                end.x += 30;
                if (end.x > 700) {
                    end.x = 700;
                }
                circle(img, end.x+3, end.y-3, 3, black);
            }
            if (is_key_pressed(264)) {
                end.y += 30;
               
                if (end.y > 600) {
                    end.y = 600;
                }
                circle(img, end.x+3, end.y-3, 3, black);
            }
            if (is_key_pressed(32)) {
                startb = false;
                endb = false;
                crop(img, start.y, start.x, end.y, end.x);
                startb = false;
                endb = false;
                cropb = false;
                draw = true;
            }
        }
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }
        
        // is_mouse_left_pressed: true only in the one frame the button goes down
        if (is_mouse_left_pressed() and rectangle==false) {
            Position pos = get_mouse_pos();
            cout << "Clicked at " << pos.x << ", " << pos.y
                << " after " << get_time() << " seconds\n";
            if ((pos.x <= 740 and pos.x >= 710) and (pos.y <= 40 and pos.y >= 10)) {
                color.r=255;
                color.g=0;
                color.b=0;
            }
            if ((pos.x <= 785 and pos.x >= 755) and (pos.y <= 40 and pos.y >= 10)) {
                draw = true;
                color.r = 0;
                color.g = 0;
                color.b = 0;
            }
            if ((pos.x <= 785 and pos.x >= 755) and (pos.y <= 80 and pos.y >= 50)) {
                color.r = 255;
                color.g = 255;
                color.b = 0;
            }
            if ((pos.x <= 740 and pos.x >= 710) and (pos.y <= 80 and pos.y >= 50)) {
                color.r = 0;
                color.g = 0;
                color.b = 255;
            }
            if ((pos.x <= 740 and pos.x >= 710) and (pos.y <= 120 and pos.y >= 90)) {
                color.r = 255;
                color.g = 165;
                color.b = 0;
            }
            if ((pos.x <= 750 and pos.x >= 710) and (pos.y <= 540 and pos.y >= 480)) {
                button(img, 0, 0, 600, 700, 210, 210, 210);
            }
            if ((pos.x <= 785 and pos.x >= 755) and (pos.y <= 120 and pos.y >= 90)) {
                color.r = 0;
                color.g = 255;
                color.b = 0;
            }
            if ((pos.x <= 740 and pos.x >= 710) and (pos.y <=175  and pos.y >= 145)) {
                tint(img, 0, 255, 0);
            }
            if ((pos.x <= 785 and pos.x >= 755) and (pos.y <= 175 and pos.y >= 145)) {
                tint(img, 0, 0, 255);
            }
            if ((pos.x <= 790 and pos.x >= 710) and (pos.y <= 215 and pos.y >= 185)) {
                gray(img);
            }
            if ((pos.x <= 790 and pos.x >= 710) and (pos.y <= 255 and pos.y >= 225)) {
                reded(img);
            }if (borded == false) {
                if ((pos.x <= 750 and pos.x >= 710) and (pos.y <= 320 and pos.y >= 280)) {
                    borded = true;
                    bordernum = 5;
                    borderc = black;
                    border(img, bordernum, borderc);
                }
            }
            if (borded == true) {
                if ((pos.x <= 790 and pos.x >= 760) and (pos.y <= 299 and pos.y >= 280)) {
                    borderc = red;
                    border(img, bordernum, borderc);
                }
            }
            if (borded == true) {
                if ((pos.x <= 790 and pos.x >= 760) and (pos.y <= 320 and pos.y >= 301)) {
                    borderc = black;
                    border(img, bordernum, borderc);
                }
            }
            if ((pos.x <= 750 and pos.x >= 710) and (pos.y <= 375 and pos.y >= 345)) {
                rectrow = 30;
                draw = false;
                rectcol = 50;
                rectangle = true;
            }
            if ((pos.x <= 790 and pos.x >= 760) and (pos.y <= 375 and pos.y >= 345)) {
                draw = false;
                radius = 30;
                circleb = true;
            }
            if ((pos.x <= 750 and pos.x >= 710) and (pos.y <= 410 and pos.y >= 390)) {
                lengtht = 70;
                draw = false;
                triangleb = true;
            }
            if ((pos.x <= 795 and pos.x >= 755) and (pos.y <= 420 and pos.y >= 390)) {
                radius = 30;
                arcb= true;
                draw = false;
            }
            if ((pos.x <= 750 and pos.x >= 710) and (pos.y <= 460 and pos.y >= 430)) {
                radius = 30;
                arcub = true;
                draw = false;
            }
            if ((pos.x <= 790 and pos.x >= 760) and (pos.y <= 460 and pos.y >= 430)) {
                liner = 30;
                linec = 4;
                lineb = true;
                draw = false;
            }
        }
        if (lineb == true) {
            if (is_key_pressed(265)) {
                liner += 10;
            }
            if (is_key_pressed(264)) {
                liner -= 10;
                if (liner< 10) {
                    rectrow = 10;
                }
            }
        }
        if (is_mouse_left_pressed() and lineb == true) {
            linep = get_mouse_pos();
            if ((linep.x < 700 and linep.x>0) and (linep.y >= 0 and linep.y <= 600)) {
                line(img, linep.y, linep.x,linec ,liner, color);
                lineb = false;
            }

        }
        if (arcub == true) {
            if (is_key_pressed(265)) {
                radius += 10;
            }
            if (is_key_pressed(264)) {
                radius -= 10;
                if (radius < 10) {
                    radius = 10;
                }
            }
        }
        if (is_mouse_left_pressed() and arcub== true) {
            arcup = get_mouse_pos();
            if ((arcup.x < 700 and arcup.x>0) and (arcup.y >= 0 and arcup.y <= 600)) {
                arcu(img, arcup.x, arcup.y, radius, color);
                arcub = false;
            }

        }
        if (arcb == true) {
            if (is_key_pressed(265)) {
                radius += 10;
            }
            if (is_key_pressed(264)) {
                radius -= 10;
                if (radius < 10) {
                    radius = 10;
                }
            }
        }
        if (is_mouse_left_pressed() and arcb == true) {
            arcp = get_mouse_pos();
            if ((arcp.x < 700 and arcp.x>0) and (arcp.y >= 0 and arcp.y <= 600)) {
                arc(img,arcp.x, arcp.y, radius, color);
                arcb = false;
            }

        }
        if (triangleb == true) {
            if (is_key_pressed(265)) {
                lengtht += 10;
            }
            if (is_key_pressed(264)) {
                lengtht -= 10;
                if (lengtht < 10) {
                    lengtht = 10;
                }
            }
        }
        if (is_mouse_left_pressed() and triangleb == true) {
            trianglep = get_mouse_pos();
            if ((trianglep.x < 700 and trianglep.x>0) and (trianglep.y >= 0 and trianglep.y <= 600)) {
                triangle(img, trianglep.y, trianglep.x, lengtht, color);
                triangleb = false;
            }

        }
        if (circleb == true) {
            if (is_key_pressed(265)) {
                radius += 10;
            }
            if (is_key_pressed(264)) {
                radius -=10;
                if (radius < 10) {
                    radius = 10;
                }
            }
        }
        if (is_mouse_left_pressed() and circleb == true) {
            circlep= get_mouse_pos();
            if ((circlep.x < 700 and circlep.x>0) and (circlep.y >= 0 and circlep.y <= 600)) {
                circle(img, circlep.x, circlep.y,radius,color);
                circleb = false;
            }

        }
        if (rectangle == true) {
            if (is_key_pressed(265)) {
                rectrow += 10;
                rectcol += 15;
            }
            if (is_key_pressed(264)) {
                rectrow -= 10;
                rectcol -= 15;
                if (rectrow < 10) {
                    rectrow = 10;
                }
                if (rectcol< 10) {
                    rectcol = 10;
                }
            }
        }
        if (is_mouse_left_pressed() and rectangle==true) {
            rect = get_mouse_pos();
            if ((rect.x < 700 and rect.x>0) and (rect.y >= 0 and rect.y <= 600)) {
                button(img, rect.y, rect.x, rect.y +rectrow, rect.x + rectcol, color.r,color.g, color.b);
                rectangle = false;
            }
           
        }
        if (borded == true and rectangle == false and circleb == false and triangleb == false and arcb == false and lineb==false) {
            if (is_key_pressed(265)) {
                bordernum += 5;
                border(img, bordernum,borderc);
            }
        }
       

        // is_mouse_left_down: true in EVERY frame while the button is held
        if (is_mouse_left_down() and draw==true) {
            Position pos = get_mouse_pos();
            if (pos.x < 700) {
                // 5x5 patch (25 pixels around cursor), clamped to image bounds
                int dy = -2;
                while (dy <= 2) {
                    int dx = -2;
                    while (dx <= 2) {
                        int px = pos.x + dx;
                        int py = pos.y + dy;
                        if (px >= 0 && px < img.W && py >= 0 && py < img.H) {
                            img.pic[py][px][0] = color.r;
                            img.pic[py][px][1] = color.g;
                            img.pic[py][px][2] = color.b;
                        }
                        dx++;
                    }
                    dy++;
                }
            }
        }
    }

    return 0;
}


/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe

Build and run on macOS:
g++ -std=c++17 paint.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app

Build and run on Linux:
g++ -std=c++17 -O2 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app
*/
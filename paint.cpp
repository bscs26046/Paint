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
    int r = 10;
    int c = 710;
    while (r < 40) {
        c = 710;
        while (c < 740) {
            img.pic[r][c][0] = 255;
            img.pic[r][c][1] = 0;
            img.pic[r][c][2] = 0;
            c++;
        }
        r++;
    }
     r = 0;
     c = 700;
    while (r < 600) {
        c = 700;
        while (c < 702) {
            img.pic[r][c][0] = 128;
            img.pic[r][c][1] = 128;
            img.pic[r][c][2] = 128;
            c++;
        }
        r++;
    }
    r = 10;
    c = 755;
    while (r < 40) {
        c = 755;
        while (c < 785) {
            img.pic[r][c][0] = 0;
            img.pic[r][c][1] = 0;
            img.pic[r][c][2] = 0;
            c++;
        }
        r++;
    }
    r = 50;
    c = 755;
    while (r < 80) {
        c = 755;
        while (c < 785) {
            img.pic[r][c][0] = 255;
            img.pic[r][c][1] = 255;
            img.pic[r][c][2] = 0;
            c++;
        }
        r++;
    }
    r = 50;
    c = 710;
    while (r < 80) {
        c = 710;
        while (c < 740) {
            img.pic[r][c][0] = 0;
            img.pic[r][c][1] = 0;
            img.pic[r][c][2] = 255;
            c++;
        }
        r++;
    }
    r = 90;
    c = 710;
    while (r < 120) {
        c = 710;
        while (c < 740) {
            img.pic[r][c][0] = 255;
            img.pic[r][c][1] = 165;
            img.pic[r][c][2] = 0;
            c++;
        }
        r++;
    }
    r = 90;
    c = 755;
    while (r < 120) {
        c = 755;
        while (c < 785) {
            img.pic[r][c][0] = 0;
            img.pic[r][c][1] = 255;
            img.pic[r][c][2] = 0;
            c++;
        }
        r++;
    }
    r = 145;
    c = 710;
    while (r < 175) {
        c = 710;
        while (c < 740) {
            img.pic[r][c][0] = 0;
            img.pic[r][c][1] = 255;
            img.pic[r][c][2] = 0;
            c++;
        }
        r++;
    }
    r = 145;
    c = 755;
    while (r < 175) {
        c = 755;
        while (c < 785) {
            img.pic[r][c][0] = 0;
            img.pic[r][c][1] = 0;
            img.pic[r][c][2] = 255;
            c++;
        }
        r++;
    }
    r = 137;
    c = 700;
    while (r < 139) {
        c = 700;
        while (c < 800) {
            img.pic[r][c][0] = 128;
            img.pic[r][c][1] = 128;
            img.pic[r][c][2] = 128;
            c++;
        }
        r++;
    }
    r = 185;
    c = 710;
    while (r < 215) {
        c = 710;
        while (c < 790) {
            img.pic[r][c][0] = 128;
            img.pic[r][c][1] = 128;
            img.pic[r][c][2] = 128;
            c++;
        }
        r++;
    }
    r = 225;
    c = 710;
    while (r < 255) {
        c = 710;
        while (c < 790) {
            img.pic[r][c][0] = 255;
            img.pic[r][c][1] = 0;
            img.pic[r][c][2] = 0;
            c++;
        }
        r++;
    }
    r = 265;
    c = 700;
    while (r < 267) {
        c = 700;
        while (c < 800) {
            img.pic[r][c][0] = 128;
            img.pic[r][c][1] = 128;
            img.pic[r][c][2] = 128;
            c++;
        }
        r++;
    }
    r = 280;
    c = 710;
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
    r = 280;
    c = 760;
    while (r < 299) {
        c = 760;
        while (c < 790) {
            img.pic[r][c][0] = 255;
            img.pic[r][c][1] = 0;
            img.pic[r][c][2] = 0;
            c++;
        }
        r++;
    }
    r = 301;
    c = 760;
    while (r < 320) {
        c = 760;
        while (c < 790) {
            img.pic[r][c][0] = 0;
            img.pic[r][c][1] = 0;
            img.pic[r][c][2] = 0;
            c++;
        }
        r++;
    }
    cout << "Hold left mouse: paint | Click: print position | Q: quit\n";
    bool borded = false;
    int bordernum = 5;
    colour borderc;
    bool text = false;
    char texts[50];
    Position post;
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
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }

        // is_mouse_left_pressed: true only in the one frame the button goes down
        if (is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            cout << "Clicked at " << pos.x << ", " << pos.y
                << " after " << get_time() << " seconds\n";
            if ((pos.x <= 740 and pos.x >= 710) and (pos.y <= 40 and pos.y >= 10)) {
                color.r=255;
                color.g=0;
                color.b=0;
            }
            if ((pos.x <= 785 and pos.x >= 755) and (pos.y <= 40 and pos.y >= 10)) {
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
        }
        if (borded == true) {
            if (is_key_pressed(265)) {
                bordernum += 5;
                border(img, bordernum,borderc);
            }
        }
       

        // is_mouse_left_down: true in EVERY frame while the button is held
        if (is_mouse_left_down()) {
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
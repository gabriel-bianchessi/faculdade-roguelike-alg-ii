// Recorta as folhas fornecidas sem redesenhar os sprites.
#include "raylib.h"
#include <algorithm>
#include <filesystem>
#include <iostream>
#include <string>

bool extract(const char* file, const char* output, int columns, int rows)
{
    Image source=LoadImage(file);
    if (!IsImageValid(source)) return false;
    Color* pixels=LoadImageColors(source);
    const int width=(source.width+columns-1)/columns, height=(source.height+rows-1)/rows;
    int left=width, top=height, right=0, bottom=0;
    for (int row=0;row<rows;++row)
        for (int column=0;column<columns;++column)
        {
            const int x0=column*source.width/columns, y0=row*source.height/rows;
            for (int y=y0;y<(row+1)*source.height/rows;++y)
                for (int x=x0;x<(column+1)*source.width/columns;++x)
                    if (pixels[y*source.width+x].a>=96)
                    {
                        left=std::min(left,x-x0); top=std::min(top,y-y0);
                        right=std::max(right,x-x0); bottom=std::max(bottom,y-y0);
                    }
        }
    // Uma janela comum a todos os quadros mantem a chave e a base da armadilha alinhadas.
    const int cell=std::max(right-left+1,bottom-top+1)+8;
    const int offsetX=(cell-(right-left+1))/2, offsetY=(cell-(bottom-top+1))/2;
    Image atlas=GenImageColor(cell*columns,cell*rows,BLANK);
    auto* data=static_cast<Color*>(atlas.data);
    const std::filesystem::path root=output;
    std::filesystem::create_directories(root/"frames");
    bool success=true;
    for (int row=0;row<rows;++row)
        for (int column=0;column<columns;++column)
        {
            Image frame=GenImageColor(cell,cell,BLANK);
            auto* frameData=static_cast<Color*>(frame.data);
            for (int y=top;y<=bottom;++y)
                for (int x=left;x<=right;++x)
                {
                    Color pixel=pixels[(row*source.height/rows+y)*source.width+column*source.width/columns+x];
                    if (pixel.a<96) continue;
                    pixel.a=255;
                    const int dx=x-left+offsetX,dy=y-top+offsetY;
                    frameData[dy*cell+dx]=pixel;
                    data[(row*cell+dy)*atlas.width+column*cell+dx]=pixel;
                }
            const std::string name=std::to_string(row)+"-"+std::to_string(column)+".png";
            success=ExportImage(frame,(root/"frames"/name).string().c_str()) && success;
            UnloadImage(frame);
        }
    success=ExportImage(atlas,(root/"atlas.png").string().c_str()) && success;
    std::cout<<output<<": "<<columns<<'x'<<rows<<", celula "<<cell<<" px\n";
    UnloadImage(atlas); UnloadImageColors(pixels); UnloadImage(source);
    return success;
}

int main()
{
    SetTraceLogLevel(LOG_WARNING);
    return extract("chave_medieval_spritesheet_768x192.png","resources/interactives/key",4,1) &&
        extract("Armadilha de espinhos em pixel art.png","resources/interactives/spikes",4,3) &&
        extract("Spritesheet de Alavanca Medieval.png","resources/interactives/lever",4,2) ? 0 : 1;
}

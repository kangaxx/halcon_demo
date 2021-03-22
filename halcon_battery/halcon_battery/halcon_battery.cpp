
#include "HalconCpp.h"
#include "HDevThread.h"
#include <iostream> 

using namespace HalconCpp;
using namespace std;

void dev_open_window_fit_image(HObject ho_Image, HTuple hv_Row, HTuple hv_Column,
    HTuple hv_WidthLimit, HTuple hv_HeightLimit, HTuple* hv_WindowHandle);

void dev_open_window_fit_image(HObject ho_Image, HTuple hv_Row, HTuple hv_Column,
    HTuple hv_WidthLimit, HTuple hv_HeightLimit, HTuple* hv_WindowHandle)
{
    HTuple  hv_MinWidth, hv_MaxWidth, hv_MinHeight;
    HTuple  hv_MaxHeight, hv_ResizeFactor, hv_ImageWidth, hv_ImageHeight;
    HTuple  hv_TempWidth, hv_TempHeight, hv_WindowWidth, hv_WindowHeight;

    if (0 != (HTuple(int((hv_WidthLimit.TupleLength()) == 0)).TupleOr(int(hv_WidthLimit < 0))))
    {
        hv_MinWidth = 500;
        hv_MaxWidth = 800;
    }
    else if (0 != (int((hv_WidthLimit.TupleLength()) == 1)))
    {
        hv_MinWidth = 0;
        hv_MaxWidth = hv_WidthLimit;
    }
    else
    {
        hv_MinWidth = ((const HTuple&)hv_WidthLimit)[0];
        hv_MaxWidth = ((const HTuple&)hv_WidthLimit)[1];
    }
    //Parse input tuple HeightLimit
    if (0 != (HTuple(int((hv_HeightLimit.TupleLength()) == 0)).TupleOr(int(hv_HeightLimit < 0))))
    {
        hv_MinHeight = 400;
        hv_MaxHeight = 600;
    }
    else if (0 != (int((hv_HeightLimit.TupleLength()) == 1)))
    {
        hv_MinHeight = 0;
        hv_MaxHeight = hv_HeightLimit;
    }
    else
    {
        hv_MinHeight = ((const HTuple&)hv_HeightLimit)[0];
        hv_MaxHeight = ((const HTuple&)hv_HeightLimit)[1];
    }
    hv_ResizeFactor = 1;
    GetImageSize(ho_Image, &hv_ImageWidth, &hv_ImageHeight);
    if (0 != (HTuple(int(hv_MinWidth > hv_ImageWidth)).TupleOr(int(hv_MinHeight > hv_ImageHeight))))
    {
        hv_ResizeFactor = (((hv_MinWidth.TupleReal()) / hv_ImageWidth).TupleConcat((hv_MinHeight.TupleReal()) / hv_ImageHeight)).TupleMax();
    }
    hv_TempWidth = hv_ImageWidth * hv_ResizeFactor;
    hv_TempHeight = hv_ImageHeight * hv_ResizeFactor;
    //Then, shrink window to maximum extents (if necessary).
    if (0 != (HTuple(int(hv_MaxWidth < hv_TempWidth)).TupleOr(int(hv_MaxHeight < hv_TempHeight))))
    {
        hv_ResizeFactor = hv_ResizeFactor * ((((hv_MaxWidth.TupleReal()) / hv_TempWidth).TupleConcat((hv_MaxHeight.TupleReal()) / hv_TempHeight)).TupleMin());
    }
    hv_WindowWidth = hv_ImageWidth * hv_ResizeFactor;
    hv_WindowHeight = hv_ImageHeight * hv_ResizeFactor;
    //Resize window
    SetWindowAttr("background_color", "black");
    OpenWindow(hv_Row, hv_Column, hv_WindowWidth, hv_WindowHeight, 0, "visible", "", &(*hv_WindowHandle));
    HDevWindowStack::Push((*hv_WindowHandle));
    if (HDevWindowStack::IsOpen())
        SetPart(HDevWindowStack::GetActive(), 0, 0, hv_ImageHeight - 1, hv_ImageWidth - 1);
    return;
}

#ifndef NO_EXPORT_MAIN
// Main procedure 
void action()
{
    // Local iconic variables
    HObject  ho_Image, ho_ImageClosing, ho_Regions;
    HObject  ho_ConnectedRegions, ho_ObjectSelected;

    // Local control variables
    HTuple  hv_Width, hv_Height, hv_WindowHandle;
    HTuple  hv_obj_num, hv_MinColumnRight, hv_MinRowRight, hv_MaxColumnLeft;
    HTuple  hv_MaxRowLeft, hv_i, hv_RowLeft, hv_ColumnLeft;
    HTuple  hv_RowRight, hv_ColumnRight;
    //打开窗口
    SetWindowAttr("background_color", "black");
    OpenWindow(0, 0, 512, 512, 0, "visible", "", &hv_WindowHandle);
    
    //读取图片文件
    ReadImage(&ho_Image, "d:/images/Camera_0_70.jpg");
    GrayClosingRect(ho_Image, &ho_ImageClosing, 300, 300);
    HImage image("d:/images/Camera_0_70.jpg");
    GetImageSize(image, &hv_Width, &hv_Height);
    image = image.GrayClosingRect(300, 300);
    //emphasize (Image, ImageEmphasize, Width, Height, 1.1)
    //dev_display (ImageClosing)
    Threshold(ho_ImageClosing, &ho_Regions, 220, 255);
    HRegion region = image.Threshold(220, 255); //Fixed Threshold
    dev_open_window_fit_image(ho_Image, 0, 0, -1, -1, &hv_WindowHandle);
    //dev_display (Regions)
    //Connection(region, &ho_ConnectedRegions);
    region = region.Connection();
    
    cout << "region count : " << region.CountObj() << endl;
    Hlong count = region.CountObj();
    hv_MinColumnRight = hv_Width;

    hv_MinRowRight = 0;
    hv_MaxColumnLeft = 0;
    hv_MaxRowLeft = 0;
    if (HDevWindowStack::IsOpen())
        SetColor(HDevWindowStack::GetActive(), "green");
    if (HDevWindowStack::IsOpen())
        DispObj(ho_Image, HDevWindowStack::GetActive());
    {
        HTuple end_val14 = count;
        HTuple step_val14 = 1;
        for (hv_i = 1; hv_i.Continue(end_val14, step_val14); hv_i += step_val14)
        {
            HObject obj = region.SelectObj(hv_i);            
            SmallestRectangle1(obj, &hv_RowLeft, &hv_ColumnLeft, &hv_RowRight,
                &hv_ColumnRight);
            if (0 != (int(hv_ColumnRight < hv_MinColumnRight)))
            {
                hv_MinColumnRight = hv_ColumnRight;
                hv_MinRowRight = ((hv_RowRight - hv_RowLeft) / 2) + hv_RowLeft;
            }
            if (0 != (int(hv_ColumnLeft > hv_MaxColumnLeft)))
            {
                hv_MaxColumnLeft = hv_ColumnLeft;
                hv_MaxRowLeft = ((hv_RowRight - hv_RowLeft) / 2) + hv_RowLeft;
            }
            //DispText(hv_WindowHandle, "左上角:" + hv_ColumnLeft + "," + hv_RowLeft + "右边:" + hv_ColumnRight + "," + hv_RowRight, "image", hv_RowRight, hv_ColumnRight, "blue",HTuple(), HTuple());
        }
    }
    // stop(...); only in hdevelop

    DispCross(hv_WindowHandle, hv_MinRowRight, hv_MinColumnRight, 20, 0);
    DispCross(hv_WindowHandle, hv_MaxRowLeft, hv_MaxColumnLeft, 20, 0);
    int input;
    cin >> input;
    //dev_set_color ('blue')
    //dev_display (ObjectSelected)

}



int main(int argc, char* argv[])
{
    int ret = 0;

    try
    {
        SetSystem("use_window_thread", "true");
        SetHcppInterfaceStringEncodingIsUtf8(false);
        SetSystem("width", 512);
        SetSystem("height", 512);

        action();

    }
    catch (HException& exception)
    {
        fprintf(stderr, "  Error #%u in %s: %s\n", exception.ErrorCode(),
            exception.ProcName().TextA(),
            exception.ErrorMessage().TextA());
        ret = 1;
    }
    return ret;
}

#endif





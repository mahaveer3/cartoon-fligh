#pragma once
#include <windows.h>
#include <objidl.h>
#include <gdiplus.h>
#include <string>
using namespace Gdiplus;
using C=unsigned;
inline Color color(C c,int alpha=255){return Color(alpha,(c>>16)&255,(c>>8)&255,c&255);}
struct Ink{
 Graphics& g;
 void line(C c,float w,float a,float b,float x,float y,int opacity=255){
  Pen pen(color(c,opacity),w);pen.SetStartCap(LineCapRound);pen.SetEndCap(LineCapRound);g.DrawLine(&pen,a,b,x,y);
 }
 void box(C c,float x,float y,float w,float h,int op=255){SolidBrush brush(color(c,op));g.FillRectangle(&brush,x,y,w,h);}
 void oval(C c,float x,float y,float rx,float ry,int op=255){SolidBrush brush(color(c,op));g.FillEllipse(&brush,x-rx,y-ry,rx*2,ry*2);}
 void poly(C c,std::initializer_list<PointF> pts,int op=255){SolidBrush brush(color(c,op));g.FillPolygon(&brush,pts.begin(),(int)pts.size());}
 void text(const wchar_t* str,float x,float y,float size,C c,C edge=0,float w=0){
 FontFamily ff(L"Arial");GraphicsPath path;StringFormat fmt;fmt.SetAlignment(StringAlignmentCenter);fmt.SetLineAlignment(StringAlignmentCenter);
 path.AddString(str,-1,&ff,FontStyleBold,size,PointF(x,y),&fmt);
 if(w){Pen pen(color(edge),w);pen.SetLineJoin(LineJoinRound);g.DrawPath(&pen,&path);}
 SolidBrush brush(color(c));g.FillPath(&brush,&path);
 }
 GraphicsState push(float x,float y,float s=1,float angle=0){
 auto k=g.Save();g.TranslateTransform(x,y);g.ScaleTransform(s,s);g.RotateTransform(angle);return k;}
 void pop(GraphicsState k){g.Restore(k);}
};

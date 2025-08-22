#include <iostream>
#include <fstream>
#include <cmath>
using namespace std;

class nothing
{
    public:
    nothing(){}
    ~nothing() {cout << "\nD1";}
    virtual void show() {cout<<"Nothing"<<endl;}
    virtual void save() {};
};

class point : public nothing
{
protected:
    double x, y;
public:
    point(double xx, double yy):nothing() {x=xx; y=yy;};
    void show() {cout << x << " " << y << endl ;};
    void save() {
        ofstream dz5("dz5.txt", ios::app);
        dz5 << endl << x << " " << y;

        dz5.close();
    };
};

class section : public point
{
protected:
    double x1, y1;
public:
    section(double xx, double yy, double xx1, double yy1):point(xx, yy) {x1=xx1; y1=yy1;};
    void show() {cout << x << " " << y << " - " << x1 << " " << y1 << endl;};
    void save() {
        ofstream dz5("dz5.txt", ios::app);
        dz5 << endl << x << " " << y << " - " << x1 << " " << y1 << endl;
        dz5.close();}
        nothing* operator*(const section& a);
    //section* operator*(section);
};

nothing* section::operator* (const section& a) {
    double xx, yy, xx1, yy1, px,py,px1,py1,g; nothing* b;
    xx = x1 - x; yy = y1 - y; xx1 = a.x1 - a.x; yy1 = a.y1 - a.y;
    double coss; coss = (xx*xx1+yy*yy1)/(sqrt(xx*xx+yy*yy)*sqrt(xx1*xx1+yy1*yy1)); g = abs(coss - 1.0);
    //cout << coss << "  " << g << endl;
    if (g > 0.001) {
            if ((((x/a.x)<=1. and (y/a.y)>=1.) || ((x/a.x)<=1. and (y/a.y)>=1.) || ((x/a.x1)<=1. and (y/a.y1)>=1.) || ((x/a.x1)<=1. and (y/a.y1)>=1.) || ((x1/a.x)<=1. and (y1/a.y)>=1.) || ((x1/a.x)<=1. and (y1/a.y)>=1.) || ((x1/a.x1)<=1. and (y1/a.y1)>=1.) || ((x1/a.x1)<=1. and (y1/a.y1)>=1.))and((x <= a.x <= x1)||(x >= a.x >= x1)||(x <= a.x1 <= x1)||(x >= a.x1 >= x1))) {
                    px = ((x*y1 - y*x1)*(a.x - a.x1) - (x - x1)*(a.x*a.y1 - a.y*a.x1))/((x - x1)*(a.y - a.y1) - (y - y1)*(a.x - a.x1));
                    py = ((x*y1 - y*x1)*(a.y - a.y1) - (y - y1)*(a.x*a.y1 - a.y*a.x1))/((x - x1)*(a.y - a.y1) - (y - y1)*(a.x - a.x1));
                    //cout << px << py;
                    b = new point (px,py);}
            else {b = new nothing(); cout << "NOTE\n";};
                    }
    else if (g <= 0.001) {
        if ((((x/y)-(x1/y1)) <= 0.001) and ((a.x/a.y)-(a.x1/a.y1)) <= 0.001) {
            //if ((x <= a.x <= x1)||(x >= a.x >= x1)||(x <= a.x1 <= x1)||(x >= a.x1 >= x1))
            if ((((x-a.x)<=(-0.001))and((a.x-x1)<=(-0.001)))||(((x-a.x)>=(0.001))and((a.x-x1)>=(0.001)))||(((x-a.x1)<=(-0.001))and((a.x1-x1)<=(-0.001)))||(((x-a.x1)>=(0.001))and((a.x1-x1)>=(0.001)))||(abs(x-a.x1)<0.001)||(abs(y-a.y1)<0.001)||(abs(x-a.x)<0.001)||(abs(y-a.y)<0.001)||(abs(x1-a.x1)<0.001)||(abs(y1-a.y1)<0.001)||(abs(x1-a.x)<0.001)||(abs(y1-a.y)<0.001))
            {
                px = max(min(x,x1),min(a.x,a.x1)); px1 = min(max(x,x1),max(a.x,a.x1));
                py = max(min(y,y1),min(a.y,a.y1)); py1 = min(max(y,y1),max(a.y,a.y1));
                //cout << px << py << px1 << py1;
                b = new section (px,py,px1,py1);
                if ((abs(px-px1)<0.001)||(abs(py-py1)<0.001)) {b = new point (px,py);};}
            else {b = new nothing(); cout << "NOTE\n";};}
        else {b = new nothing(); cout << "NOTE\n";};
        }
    else {b = new nothing(); cout << "NOTE\n";}

    return b;
};

int main () {
section a(1,2,4,2);
section b(3,1,3,4);
section c(1,2,4,8);
section d(2,4,8,16);
section f(4,8,8,16);
section e(4,8,7,12);
section g(2,2,5,8);
section s(9,10,7,9);
section i(8,16,16,32);
nothing *l; nothing *p;
nothing *h; nothing *v;
nothing *k; nothing *z; nothing *q;
l=a*b; p=c*e;
h=c*d; v=c*g;
k=c*f; z=c*s; q=c*i;
l -> show();
h -> show();
k -> show();
p -> show();
v -> show();
z -> show();
q -> show();
l -> save();
h -> save();

delete l;
delete h;
}

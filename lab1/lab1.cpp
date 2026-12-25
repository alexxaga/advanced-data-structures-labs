#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
enum class Type { Lecture, Practice, Exam };
struct Lesson { string name; int start, finish; Type type; int students; };
struct Pair { string id; int x,y; };
int key(const Lesson& a, bool earliestFinish, bool extra) {
    return earliestFinish ? a.finish + (extra && a.type == Type::Exam ? 60 : 0) : a.start;
}
void run(const Lesson* data, int n, bool earliestFinish, bool extra) {
    vector<Lesson> a(data,data+n);
    sort(a.begin(),a.end(),[&](const Lesson& x,const Lesson& y){
        int kx=key(x,earliestFinish,extra), ky=key(y,earliestFinish,extra);
        return kx!=ky ? kx<ky : x.name<y.name;
    });
    cout << "\nStrategy " << (earliestFinish?1:2) << ", exam break=" << extra << '\n';
    int free=0,count=0,used=0; string selected;
    for(const auto& x:a){
        int before=free; bool ok=x.start>=free;
        if(ok){free=x.finish+(extra && x.type==Type::Exam?60:0); ++count; used+=x.finish-x.start; selected+=x.name+" ";}
        cout<<x.name<<' '<<key(x,earliestFinish,extra)<<' '<<before<<' '<<x.start<<' '<<(ok?"accept":"reject")<<' '<<free<<'\n';
    }
    cout<<"Selected: "<<selected<<" | count="<<count<<", minutes="<<used<<", rejected="<<n-count<<'\n';
}
int main(){
    int coins[]={4,3,1}, sum=6,total=0;
    cout<<"Task 1\n";
    for(int c:coins){int q=sum/c; total+=q; sum%=c; if(q)cout<<c<<" x "<<q<<'\n';}
    cout<<"Greedy count="<<total<<"; optimal: 3+3, count=2\n";
    Pair p[]={{"A",5,12},{"B",2,9},{"C",8,10},{"D",1,15},{"E",6,7},{"F",4,11},{"G",9,13},{"H",3,8},{"I",7,14},{"J",0,6}};
    cout<<"\nTask 2\nOriginal: "; for(auto x:p)cout<<x.id<<' '; cout<<'\n';
    for(int mode=0;mode<3;++mode){
        auto a=vector<Pair>(begin(p),end(p));
        auto k=[&](Pair x){return mode==0?x.x:mode==1?x.y:x.y-x.x;};
        sort(a.begin(),a.end(),[&](Pair x,Pair y){return k(x)!=k(y)?k(x)<k(y):x.id<y.id;});
        cout<<"Criterion "<<mode+1<<": "; for(auto x:a)cout<<x.id<<'('<<k(x)<<") "; cout<<'\n';
    }
    Lesson a[]={
        {"A",480,660,Type::Lecture,30},{"B",490,540,Type::Practice,20},{"C",540,600,Type::Exam,25},
        {"D",600,630,Type::Lecture,30},{"E",630,660,Type::Practice,18},{"F",660,720,Type::Lecture,40},
        {"G",670,700,Type::Practice,22},{"H",700,730,Type::Exam,25},{"I",730,760,Type::Lecture,35},
        {"J",760,790,Type::Practice,18},{"K",790,820,Type::Lecture,30},{"L",820,850,Type::Exam,28},
        {"M",850,880,Type::Practice,20},{"N",880,910,Type::Lecture,35},{"O",910,940,Type::Practice,22}};
    cout<<"\nMain data\n";
    for(bool extra:{false,true})for(bool s:{true,false})run(a,15,s,extra);
    Lesson b[]={{"P",480,720,Type::Lecture,30},{"Q",490,540,Type::Practice,20},{"R",540,600,Type::Exam,25},{"S",660,700,Type::Practice,20},{"T",700,720,Type::Lecture,30}};
    cout<<"\nCounterexample\n";run(b,5,true,true);run(b,5,false,true);
}

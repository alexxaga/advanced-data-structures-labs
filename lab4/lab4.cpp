#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <set>
#include <string>
#include <stdexcept>
#include <cassert>
using namespace std;
enum class DsuMode { Basic, PathCompression, UnionBySize, UnionByRank, SizeAndCompression };
class DisjointSet {
    vector<int> parent, size, rank;
    DsuMode mode;
    int components;
    long long steps=0;
    void check(int x) const { if(x<0 || x>=int(parent.size())) throw out_of_range("ID"); }
public:
    explicit DisjointSet(int n, DsuMode m=DsuMode::SizeAndCompression):mode(m),components(n) {
        if(n<0) throw invalid_argument("n");
        parent.resize(n); size.assign(n,1); rank.assign(n,0);
        for(int i=0;i<n;++i) parent[i]=i;
    }
    int Find(int x) {
        check(x); int root=x;
        while(parent[root]!=root){root=parent[root]; ++steps;}
        if(mode==DsuMode::PathCompression || mode==DsuMode::SizeAndCompression)
            while(parent[x]!=x){int next=parent[x]; parent[x]=root; x=next;}
        return root;
    }
    bool Union(int x,int y){
        int a=Find(x),b=Find(y); if(a==b)return false;
        if((mode==DsuMode::UnionBySize || mode==DsuMode::SizeAndCompression) && size[a]<size[b]) swap(a,b);
        if(mode==DsuMode::UnionByRank){if(rank[a]<rank[b])swap(a,b); if(rank[a]==rank[b])++rank[a];}
        parent[b]=a; size[a]+=size[b]; --components; return true;
    }
    bool Connected(int a,int b){return Find(a)==Find(b);}
    int CountSets() const {int c=0; for(int i=0;i<int(parent.size());++i)c+=parent[i]==i;return c;}
    int Components() const{return components;}
    int GetSize(int x){return size[Find(x)];}
    int GetDepth(int x) const {check(x);int d=0;while(parent[x]!=x){x=parent[x];++d;}return d;}
    int MaxDepth() const {int d=0;for(int i=0;i<int(parent.size());++i)d=max(d,GetDepth(i));return d;}
    void ResetSteps(){steps=0;} long long GetSteps()const{return steps;}
    void PrintParents()const{for(int x:parent)cout<<x<<' ';cout<<'\n';}
    void PrintRank()const{for(int x:rank)cout<<x<<' ';cout<<'\n';}
    map<int,vector<int>> Groups(){map<int,vector<int>> g;for(int i=0;i<int(parent.size());++i)g[Find(i)].push_back(i);return g;}
    void PrintSets(){for(auto &p:Groups()){cout<<"{";for(int x:p.second)cout<<x<<' ';cout<<"} size="<<p.second.size()<<'\n';}}
};
enum class AccountType {Personal,Work};
struct Account {string Name; AccountType Type; vector<string> Emails;};
DisjointSet accountsDSU(const vector<Account>& a){DisjointSet d(a.size());for(int i=0;i<int(a.size());++i)for(int j=i+1;j<int(a.size());++j)for(auto &x:a[i].Emails)for(auto &y:a[j].Emails)if(x==y)d.Union(i,j);return d;}
void printAccounts(const vector<Account>& a,DisjointSet& d){for(auto &p:d.Groups()){set<string> emails;for(int i:p.second){cout<<i<<' ';emails.insert(a[i].Emails.begin(),a[i].Emails.end());}cout<<": ";for(auto &e:emails)cout<<e<<' ';cout<<'\n';}}
enum class Relation{Equal,NotEqual}; struct Constraint{int A,B;Relation Type;};
bool compatible(const vector<Constraint>& c){DisjointSet d(6);for(auto e:c)if(e.Type==Relation::Equal)d.Union(e.A,e.B);bool ok=true;for(auto e:c)if(e.Type==Relation::NotEqual && d.Connected(e.A,e.B)){cout<<"Conflict "<<e.A<<" != "<<e.B<<'\n';ok=false;}return ok;}
int areas(const vector<vector<int>>& a){int r=a.size(),c=r?a[0].size():0;DisjointSet d(r*c);for(int i=0;i<r;++i)for(int j=0;j<c;++j)if(a[i][j]){if(i+1<r&&a[i+1][j])d.Union(i*c+j,(i+1)*c+j);if(j+1<c&&a[i][j+1])d.Union(i*c+j,i*c+j+1);}map<int,int> ids,sizes;int k=0;for(int i=0;i<r;++i){for(int j=0;j<c;++j){int label=0;if(a[i][j]){int root=d.Find(i*c+j);if(!ids.count(root))ids[root]=++k;label=ids[root];++sizes[label];}cout<<label<<' ';}cout<<'\n';}cout<<"Areas: "<<k<<" sizes: ";for(auto p:sizes)cout<<p.second<<' ';cout<<'\n';return k;}
class DynamicGrid{DisjointSet d{12};bool active[3][4]{};int k=0;public:int activate(int i,int j){if(i<0||i>=3||j<0||j>=4)throw out_of_range("cell");if(active[i][j])return k;active[i][j]=true;++k;int dr[]={1,-1,0,0},dc[]={0,0,1,-1};for(int t=0;t<4;++t){int x=i+dr[t],y=j+dc[t];if(x>=0&&x<3&&y>=0&&y<4&&active[x][y]&&d.Union(i*4+j,x*4+y))--k;}return k;}};
enum class DeviceType{Computer,Server,Switch,Router};enum class LinkStatus{Active,Planned,Disabled};struct Device{int Id;string Name;DeviceType Type;};struct NetworkLink{int From,To,Cost;LinkStatus Status;};
using L=LinkStatus;
vector<Device> devices={{0,"PC-01",DeviceType::Computer},{1,"PC-02",DeviceType::Computer},{2,"Switch-01",DeviceType::Switch},{3,"Server-01",DeviceType::Server},{4,"Switch-02",DeviceType::Switch},{5,"Server-02",DeviceType::Server},{6,"Router-01",DeviceType::Router},{7,"PC-03",DeviceType::Computer}};
vector<NetworkLink> original={{0,1,4,L::Active},{0,2,3,L::Planned},{1,2,2,L::Active},{1,3,5,L::Planned},{2,3,6,L::Planned},{3,4,4,L::Active},{4,5,2,L::Active},{3,5,7,L::Active},{5,6,3,L::Planned},{4,6,5,L::Planned},{6,7,4,L::Active},{5,7,6,L::Planned}};
DisjointSet network(const vector<NetworkLink>& links){DisjointSet d(devices.size());for(auto e:links)if(e.Status==L::Active&&!d.Union(e.From,e.To))cout<<"Cycle: "<<e.From<<'-'<<e.To<<'\n';return d;}
void showNetwork(DisjointSet& d){for(auto &p:d.Groups()){for(int i:p.second)cout<<devices[i].Name<<' ';cout<<"size="<<p.second.size()<<'\n';}cout<<"Components: "<<d.Components()<<" additional: "<<d.Components()-1<<'\n';}
pair<int,long long> kruskal(vector<NetworkLink> links){sort(links.begin(),links.end(),[](auto a,auto b){return a.Cost<b.Cost;});DisjointSet d(devices.size());int count=0;long long total=0;for(auto e:links)if(e.Status!=L::Disabled&&d.Union(e.From,e.To)){++count;total+=e.Cost;cout<<e.From<<'-'<<e.To<<": "<<e.Cost<<'\n';if(count==int(devices.size())-1)break;}cout<<"Edges: "<<count<<" total: "<<total<<(count==int(devices.size())-1?" MST":" forest")<<'\n';return {count,total};}
void menu(){auto links=original;auto d=network(links);int cmd,a,b;while(cout<<"0 exit, 1 connected, 2 groups, 3 activate, 4 disable\n",cin>>cmd&&cmd){if(cmd==2){showNetwork(d);continue;}if(cmd<1||cmd>4)continue;if(!(cin>>a>>b))break;if(a<0||a>=8||b<0||b>=8||a==b){cout<<"Invalid IDs\n";continue;}if(cmd==1){cout<<d.Connected(a,b)<<'\n';continue;}auto it=find_if(links.begin(),links.end(),[&](auto e){return (e.From==a&&e.To==b)||(e.From==b&&e.To==a);});if(it==links.end()){cout<<"Unknown link\n";continue;}it->Status=cmd==3?L::Active:L::Disabled;d=network(links);showNetwork(d);}}
int main(int argc,char** argv){cout<<boolalpha;
cout<<"Task 1-2\n";DisjointSet b(8,DsuMode::Basic);for(auto p:vector<pair<int,int>>{{0,1},{1,2},{3,4},{5,6},{6,7}}){b.Union(p.first,p.second);b.PrintParents();}cout<<b.Connected(0,2)<<' '<<b.Connected(0,4)<<'\n';b.PrintSets();cout<<b.CountSets()<<' '<<b.Components()<<'\n';b.Union(0,3);b.Union(0,5);cout<<"All: "<<b.Components()<<'\n';
cout<<"Task 3: n depth steps\n";for(int n:{10,100,1000}){DisjointSet d(n,DsuMode::Basic);for(int i=0;i<n-1;++i)d.Union(i+1,i);d.ResetSteps();d.Find(0);cout<<n<<' '<<d.MaxDepth()<<' '<<d.GetSteps()<<'\n';}
cout<<"Task 4: n first second depth\n";for(int n:{8,10,100,1000}){DisjointSet d(n,DsuMode::PathCompression);for(int i=0;i<n-1;++i)d.Union(i+1,i);if(n==8)d.PrintParents();d.ResetSteps();int root=d.Find(0);auto first=d.GetSteps();if(n==8)d.PrintParents();d.ResetSteps();assert(d.Find(0)==root);cout<<n<<' '<<first<<' '<<d.GetSteps()<<' '<<d.MaxDepth()<<'\n';}
cout<<"Task 5\n";DisjointSet s(5,DsuMode::UnionBySize);s.Union(0,1);s.Union(1,2);s.Union(3,4);cout<<s.GetSize(0)<<' '<<s.GetSize(3)<<'\n';s.Union(0,3);cout<<s.GetSize(4)<<'\n';
cout<<"Task 6\n";DisjointSet r(8,DsuMode::UnionByRank);for(auto p:vector<pair<int,int>>{{0,1},{2,3},{4,5},{6,7},{0,2},{4,6},{0,4}}){cout<<p.first<<'-'<<p.second<<'\n';r.Union(p.first,p.second);r.PrintParents();r.PrintRank();}
cout<<"Task 7: mode depth union find1 find2\n";for(int m=0;m<5;++m){DisjointSet d(1000,DsuMode(m));for(int i=0;i<999;++i)d.Union(i+1,i);cout<<m<<' '<<d.MaxDepth()<<' '<<d.GetSteps();for(int j=0;j<2;++j){d.ResetSteps();for(int i=0;i<1000;++i)d.Find(i);cout<<' '<<d.GetSteps();}cout<<'\n';}
cout<<"Task 8\n";using A=AccountType;vector<Account> a={{"Anna",A::Personal,{"a@test.example","b@test.example"}},{"Anna",A::Work,{"b@test.example","c@test.example"}},{"A. Ivanova",A::Personal,{"c@test.example"}},{"Ivan",A::Work,{"d@test.example"}},{"Ivan",A::Personal,{"e@test.example"}},{"Petr",A::Work,{"d@test.example","f@test.example"}}};auto ad=accountsDSU(a);printAccounts(a,ad);assert(!ad.Connected(3,4)&&ad.Connected(0,2));a.push_back({"Bridge",A::Work,{"c@test.example","d@test.example"}});a.push_back({"New",A::Personal,{"g@test.example"}});auto ad2=accountsDSU(a);printAccounts(a,ad2);
cout<<"Task 9\n";using R=Relation;vector<Constraint> c={{0,1,R::Equal},{1,2,R::Equal},{3,4,R::Equal},{0,2,R::NotEqual},{2,3,R::NotEqual},{4,5,R::NotEqual}};bool ok=compatible(c);cout<<ok<<'\n';assert(!ok);c[3].B=5;ok=compatible(c);cout<<ok<<'\n';assert(ok);
cout<<"Task 10\n";vector<vector<int>> grid={{1,1,0,0,1},{0,1,0,1,1},{0,0,0,0,0},{1,0,1,1,0}};assert(areas(grid)==4);grid[1][2]=1;grid[3][1]=1;areas(grid);
cout<<"Task 11\n";DynamicGrid dg;vector<int> expected={1,2,1,2,2,1,1};int i=0;for(auto p:vector<pair<int,int>>{{0,0},{0,2},{0,1},{2,3},{1,3},{0,3},{0,3}}){int k=dg.activate(p.first,p.second);cout<<k<<' ';assert(k==expected[i++]);}cout<<'\n';
cout<<"Task 12\n";auto links=original;auto net=network(links);showNetwork(net);for(auto p:vector<pair<int,int>>{{0,2},{0,3},{3,5},{6,7},{5,7}})cout<<p.first<<'-'<<p.second<<' '<<net.Connected(p.first,p.second)<<'\n';links[4].Status=links[8].Status=L::Active;net=network(links);showNetwork(net);assert(net.Components()==1);links[4].Status=L::Disabled;net=network(links);showNetwork(net);assert(net.Components()==2);
cout<<"Task 13\n";auto mst=kruskal(original);assert(mst.first==7&&mst.second==23);links=original;links[3].Cost=1;links[10].Cost=8;kruskal(links);for(auto &e:links)if(e.From==7||e.To==7)e.Status=L::Disabled;assert(kruskal(links).first==6);
cout<<"Task 14\n";int before=b.Components();assert(!b.Union(0,7)&&b.Components()==before);assert(areas(vector<vector<int>>(2,vector<int>(3)))==0);DisjointSet empty(0);assert(empty.CountSets()==0);bool rejected=false;try{b.Find(8);}catch(const out_of_range&){rejected=true;}assert(rejected);cout<<"All 10 test scenarios passed\n";if(argc>1&&string(argv[1])=="--menu")menu();}

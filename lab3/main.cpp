#include <algorithm>
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <sstream>
#include <stdexcept>
#include <set>
#include <iterator>
#include <cstdlib>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;
enum class WorkArea { Frontend, Backend, Database, Testing, Security, DevOps };
enum class TaskStatus { Backlog, InProgress, Completed };
struct SprintItem { int Id; string Title; WorkArea Area; TaskStatus Status; int Hours, Value; };
using TaskList=vector<SprintItem>; using DpTable=vector<vector<int>>;
const string areas[]={"Frontend","Backend","Database","Testing","Security","DevOps"};
const string statuses[]={"Backlog","InProgress","Completed"};
using A=WorkArea; using S=TaskStatus;
SprintItem initialTasks[]={
{1,"Авторизация",A::Backend,S::Backlog,5,11},
{2,"Главная страница",A::Frontend,S::Backlog,4,8},
{3,"Индексы базы данных",A::Database,S::Backlog,3,7},
{4,"Логирование",A::Backend,S::Backlog,2,4},
{5,"API заказов",A::Backend,S::Backlog,7,14},
{6,"Автотесты API",A::Testing,S::Backlog,6,12},
{7,"Адаптивная вёрстка",A::Frontend,S::Backlog,4,9},
{8,"Аудит прав доступа",A::Security,S::Backlog,6,13},
{9,"CI сборка",A::DevOps,S::Backlog,3,6},
{10,"Уведомления",A::Backend,S::Backlog,4,7},
{11,"Кэширование",A::Backend,S::Backlog,5,10},
{12,"Тесты интерфейса",A::Testing,S::Backlog,3,5},
{13,"Прототип страницы",A::Frontend,S::Completed,2,3},
{14,"Миграция профиля",A::Database,S::Completed,4,6},
{15,"Документация",A::DevOps,S::InProgress,2,3}};
TaskList backlog(const TaskList& a){TaskList b; for(auto& x:a)if(x.Status==S::Backlog)b.push_back(x);return b;}
void validate(const TaskList& a,int t){if(t<0||t>10000||a.size()>1000)throw invalid_argument("Недопустимый размер");set<int> ids;for(auto& x:a)if(x.Id<=0||!ids.insert(x.Id).second||x.Hours<=0||x.Value<0||x.Value>1000000||x.Title.empty()||(int)x.Area<0||(int)x.Area>5||(int)x.Status<0||(int)x.Status>2)throw invalid_argument("Некорректная задача");}
int SolveRecursive(const TaskList& a,int n,int t,long long& calls){++calls;if(!n||!t)return 0;auto& x=a[n-1];int v=SolveRecursive(a,n-1,t,calls);if(x.Hours<=t)v=max(v,x.Value+SolveRecursive(a,n-1,t-x.Hours,calls));return v;}
int SolveMemo(const TaskList& a,int n,int t,DpTable& m,long long& states){if(!n||!t)return 0;int& v=m[n][t];if(v!=-1)return v;++states;auto& x=a[n-1];v=SolveMemo(a,n-1,t,m,states);if(x.Hours<=t)v=max(v,x.Value+SolveMemo(a,n-1,t-x.Hours,m,states));return v;}
DpTable BuildDpTable(const TaskList& a,int t){validate(a,t);DpTable d(a.size()+1,vector<int>(t+1));for(size_t i=1;i<=a.size();++i)for(int j=0;j<=t;++j){auto& x=a[i-1];d[i][j]=d[i-1][j];if(x.Hours<=j)d[i][j]=max(d[i][j],d[i-1][j-x.Hours]+x.Value);}return d;}
TaskList RestoreTasks(const TaskList& a,const DpTable& d,int t){TaskList r;for(int i=(int)a.size();i>0;--i)if(d[i][t]!=d[i-1][t]){r.push_back(a[i-1]);t-=a[i-1].Hours;}reverse(r.begin(),r.end());return r;}
TaskList greedy(TaskList a,int t){sort(a.begin(),a.end(),[](auto& x,auto& y){long long l=1LL*x.Value*y.Hours,r=1LL*y.Value*x.Hours;return l==r?x.Id<y.Id:l>r;});TaskList b;for(auto& x:a)if(x.Hours<=t){b.push_back(x);t-=x.Hours;}return b;}
int compact(const TaskList& a,int t){vector<int>d(t+1);for(auto& x:a)for(int j=t;j>=x.Hours;--j)d[j]=max(d[j],d[j-x.Hours]+x.Value);return d[t];}
int hours(const TaskList& a){int h=0;for(auto& x:a)h+=x.Hours;return h;}int value(const TaskList& a){int v=0;for(auto& x:a)v+=x.Value;return v;}
bool correct(const TaskList& a,int t,int v){set<int> ids;for(auto& x:a)if(x.Status!=S::Backlog||!ids.insert(x.Id).second)return false;return hours(a)<=t&&value(a)==v;}
void show(const TaskList& a){cout<<"ID | Название | Область | Статус | Часы | Полезность\n";for(auto& x:a)cout<<x.Id<<" | "<<x.Title<<" | "<<areas[(int)x.Area]<<" | "<<statuses[(int)x.Status]<<" | "<<x.Hours<<" | "<<x.Value<<'\n';}
void table(const DpTable& d,int limit=10000){int t=min((int)d[0].size()-1,limit);cout<<setw(4)<<"i/t";for(int j=0;j<=t;++j)cout<<setw(5)<<j;cout<<'\n';for(size_t i=0;i<d.size();++i){cout<<setw(4)<<i;for(int j=0;j<=t;++j)cout<<setw(5)<<d[i][j];cout<<'\n';}if(t<(int)d[0].size()-1)cout<<"Показаны первые "<<t+1<<" столбцов\n";}
void plan(const TaskList& a,int t){auto d=BuildDpTable(a,t);auto r=RestoreTasks(a,d,t);show(r);cout<<"Доступно задач: "<<a.size()<<"; выбрано: "<<r.size()<<"; лимит: "<<t<<"; занято: "<<hours(r)<<"; свободно: "<<t-hours(r)<<"; полезность: "<<value(r)<<"\nПроверка: "<<(correct(r,t,d.back()[t])?"OK":"FAIL")<<'\n';int counts[6]={};for(auto& x:r)++counts[(int)x.Area];for(int i=0;i<6;++i)cout<<areas[i]<<": "<<counts[i]<<' ';cout<<'\n';}
DpTable FindMinPath(const int (&c)[4][4]){DpTable d(4,vector<int>(4));for(int i=0;i<4;++i)for(int j=0;j<4;++j)d[i][j]=c[i][j]+(i&&j?min(d[i-1][j],d[i][j-1]):i?d[i-1][j]:j?d[i][j-1]:0);return d;}
void path(const int (&c)[4][4]){auto d=FindMinPath(c);vector<pair<int,int>> p;int i=3,j=3;while(true){p.push_back({i,j});if(!i&&!j)break;if(i&&(!j||d[i-1][j]<=d[i][j-1]))--i;else --j;}reverse(p.begin(),p.end());table(d);int sum=0;for(auto [r,s]:p){cout<<'('<<r<<','<<s<<") ";sum+=c[r][s];}cout<<"\nСтоимость: "<<d[3][3]<<"; проверка: "<<(sum==d[3][3]?"OK":"FAIL")<<'\n';}
void paths(){int c[4][4]={{1,3,1,2},{2,1,2,3},{4,2,1,1},{3,3,2,1}};path(c);c[1][0]=8;c[0][1]=1;cout<<"После изменения (1,0)=8, (0,1)=1:\n";path(c);}
SprintItem sample(int id,int h,int v){return {id,string(1,char('A'+id-1)),A::Backend,S::Backlog,h,v};}
void compare(const TaskList& a,int t){auto d=BuildDpTable(a,t);auto g=greedy(a,t);cout<<"DP="<<d.back()[t]<<"; greedy="<<value(g)<<'\n';}
void check(bool b,const string& name){cout<<name<<": "<<(b?"OK":"FAIL")<<'\n';if(!b)throw runtime_error("Тест не пройден");}
void tests(){TaskList a={sample(1,3,5),sample(2,4,6),sample(3,5,9),sample(4,2,4)};auto d=BuildDpTable(a,7);table(d);long long c=0,s=0;DpTable m(5,vector<int>(8,-1));int r=SolveRecursive(a,4,7,c),v=SolveMemo(a,4,7,m,s);cout<<"A-D: "<<r<<"; вызовы="<<c<<"; состояния="<<s<<'\n';check(r==13&&v==13&&correct(RestoreTasks(a,d,7),7,13),"A-D");check(BuildDpTable(a,0).back()[0]==0&&RestoreTasks(a,BuildDpTable(a,0),0).empty(),"Нулевой лимит");auto z=a;for(auto& x:z)x.Status=S::Completed;check(BuildDpTable(backlog(z),7).back()[7]==0,"Нет Backlog");check(BuildDpTable(a,1).back()[1]==0,"Все длиннее лимита");TaskList b={sample(1,2,5),sample(2,2,5)};check(correct(RestoreTasks(b,BuildDpTable(b,2),2),2,5),"Равные оптимумы");z=a;z.push_back({5,"Done",A::Backend,S::Completed,1,999});check(BuildDpTable(backlog(z),7).back()[7]==13,"Completed исключены");for(int k=0;k<2;++k){z=a;if(k)z[0].Value=-1;else z[0].Hours=0;bool rejected=false;try{BuildDpTable(z,7);}catch(const invalid_argument&){rejected=true;}check(rejected,k?"Value < 0":"Hours <= 0");}check(BuildDpTable(a,7)==d&&compact(a,7)==13,"Повтор и DP 1D");TaskList counter={sample(1,10,60),sample(2,20,100),sample(3,30,120)};compare(counter,50);check(BuildDpTable(counter,50).back()[50]==220&&value(greedy(counter,50))==160,"Контрпример");}
void experiments(){TaskList all(begin(initialTasks),end(initialTasks));auto a=backlog(all);cout<<"Лимит | число | часы | DP | greedy | ID\n";for(int t:{10,16,18,20,25}){auto d=BuildDpTable(a,t);auto r=RestoreTasks(a,d,t);cout<<t<<" | "<<r.size()<<" | "<<hours(r)<<" | "<<value(r)<<" | "<<value(greedy(a,t))<<" | ";for(auto& x:r)cout<<x.Id<<' ';cout<<'\n';}for(auto& x:all)x.Status=S::Backlog;cout<<"n | рекурсия | memo | DP ячеек | оптимум\n";for(int n:{5,10,15}){TaskList b(all.begin(),all.begin()+n);long long c=0,s=0;DpTable m(n+1,vector<int>(19,-1));int r=SolveRecursive(b,n,18,c),v=SolveMemo(b,n,18,m,s),d=BuildDpTable(b,18).back()[18];check(r==v&&v==d&&d==compact(b,18),"Совпадение");cout<<n<<" | "<<c<<" | "<<s<<" | "<<n*19<<" | "<<d<<'\n';}}
string line(const string& prompt){cout<<prompt;string s;if(!getline(cin,s))exit(0);return s;}
int number(const string& p,int lo,int hi){while(true){istringstream s(line(p));int v;char c;if(s>>v&&!(s>>c)&&v>=lo&&v<=hi)return v;cout<<"Некорректный ввод\n";}}
SprintItem input(int id){string title;do{title=line("Название: ");}while(title.find_first_not_of(" \t")==string::npos);for(int i=0;i<6;++i)cout<<i<<"="<<areas[i]<<' ';cout<<'\n';auto a=(A)number("Область: ",0,5);cout<<"0=Backlog 1=InProgress 2=Completed\n";auto s=(S)number("Статус: ",0,2);int h=number("Часы: ",1,1000000),v=number("Полезность: ",0,1000000);return {id,title,a,s,h,v};}
int main(int argc,char** argv){
#ifdef _WIN32
SetConsoleOutputCP(CP_UTF8);SetConsoleCP(CP_UTF8);
#endif
if(argc>1&&string(argv[1])=="--test"){tests();experiments();paths();return 0;}TaskList tasks(begin(initialTasks),end(initialTasks));int t=18;while(true){cout<<"\nПЛАНИРОВЩИК СПРИНТА\n1. Все задачи\n2. Добавить\n3. Изменить\n4. Удалить\n5. Лимит\n6. План DP\n7. Таблица DP\n8. Сравнить с жадным\n9. Маршрут\n10. Тесты и эксперименты\n0. Выход\n";int k=number("Команда: ",0,10);try{auto a=backlog(tasks);if(k==0)return 0;if(k==1)show(tasks);if(k>=2&&k<=4){int id=number("ID: ",1,2147483647);auto it=find_if(tasks.begin(),tasks.end(),[&](auto& x){return x.Id==id;});if(k==2){if(it!=tasks.end()||tasks.size()>=1000)cout<<"ID занят или список полон\n";else tasks.push_back(input(id));}else if(it==tasks.end())cout<<"ID не найден\n";else if(k==3)*it=input(id);else tasks.erase(it);}if(k==5)t=number("Лимит: ",0,10000);if(k==6)plan(a,t);if(k==7)table(BuildDpTable(a,t),30);if(k==8)compare(a,t);if(k==9)paths();if(k==10){tests();experiments();}}catch(const exception& e){cout<<e.what()<<'\n';}}}

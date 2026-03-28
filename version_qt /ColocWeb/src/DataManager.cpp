#include "DataManager.h"
#include <QDateTime>
#include <QRandomGenerator>

DataManager& DataManager::instance(){static DataManager i;return i;}
DataManager::DataManager(QObject *p):QObject(p){load();}
QString DataManager::dataPath(){
    QString d=QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(d);return d+"/data.json";
}
void DataManager::load(){
    QFile f(dataPath());if(!f.exists()){save();return;}
    if(!f.open(QIODevice::ReadOnly))return;
    QJsonObject root=QJsonDocument::fromJson(f.readAll()).object();f.close();
    m_users.clear();for(auto v:root["users"].toArray())m_users.append(User::fromJson(v.toObject()));
    m_tasks.clear();for(auto v:root["tasks"].toArray())m_tasks.append(Task::fromJson(v.toObject()));
    m_abos.clear();for(auto v:root["abos"].toArray())m_abos.append(Abonnement::fromJson(v.toObject()));
    m_recipes.clear();for(auto v:root["recipes"].toArray())m_recipes.append(Recipe::fromJson(v.toObject()));
    if(root.contains("finances"))m_finances=Finances::fromJson(root["finances"].toObject());
}
void DataManager::save(){
    QJsonObject root;QJsonArray u,t,a,r;
    for(auto &x:m_users)u.append(x.toJson());for(auto &x:m_tasks)t.append(x.toJson());
    for(auto &x:m_abos)a.append(x.toJson());for(auto &x:m_recipes)r.append(x.toJson());
    root["users"]=u;root["tasks"]=t;root["abos"]=a;root["recipes"]=r;root["finances"]=m_finances.toJson();
    QFile f(dataPath());if(!f.open(QIODevice::WriteOnly))return;
    f.write(QJsonDocument(root).toJson());f.close();
}
QString DataManager::generateCode(int len){
    const QString c="ABCDEFGHJKLMNPQRSTUVWXYZ23456789";QString code;
    for(int i=0;i<len;i++)code+=c[QRandomGenerator::global()->bounded(c.size())];return code;
}
bool DataManager::registerUser(const User &u){
    for(auto &x:m_users)if(x.email==u.email)return false;
    User n=u;QString code;
    do{code=generateCode();}while([&]{for(auto &x:m_users)if(x.member==code)return true;return false;}());
    n.member=code;n.foyer=code;m_users.append(n);save();return true;
}
User* DataManager::loginUser(const QString &id,const QString &pwd){
    for(int i=0;i<m_users.size();i++)
        if((m_users[i].email==id||m_users[i].member==id)&&m_users[i].password==pwd)
            {m_idx=i;m_cur=&m_users[i];return m_cur;}
    return nullptr;
}
void DataManager::logout(){m_cur=nullptr;m_idx=-1;}
void DataManager::updateProfile(const User &u){if(m_idx<0)return;m_users[m_idx]=u;m_cur=&m_users[m_idx];save();}
void DataManager::deleteAccount(){if(m_idx<0)return;m_users.removeAt(m_idx);m_cur=nullptr;m_idx=-1;save();}
QList<User> DataManager::foyerMembers(){
    if(!m_cur)return{};QString f=m_cur->foyer;QList<User> res;
    for(auto &u:m_users)if(u.foyer==f||u.member==f)res.append(u);return res;
}
bool DataManager::inviteMember(const QString &code){
    if(!m_cur)return false;
    for(auto &u:m_users)if(u.member==code){u.foyer=m_cur->foyer;save();return true;}
    return false;
}
bool DataManager::verifyFoyer(const QString &code){
    for(auto &u:m_users)if(u.member==code)return true;return false;
}
void DataManager::leaveFoyer(){
    if(m_idx<0)return;m_users[m_idx].foyer=m_users[m_idx].member;m_cur=&m_users[m_idx];save();
}
QList<Task> DataManager::tasks(){return m_tasks;}
void DataManager::addTask(Task t){
    t.id=QDateTime::currentMSecsSinceEpoch(); t.status="todo";
    if(t.date.isEmpty())t.date=QDate::currentDate().toString("yyyy-MM-dd");
    m_tasks.prepend(t);save();
}
void DataManager::toggleTask(qint64 id){
    for(auto &t:m_tasks){
        if(t.id==id){
            if(t.status=="todo") t.status="inprogress";
            else if(t.status=="inprogress") t.status="done";
            else t.status="todo";
            break;
        }
    }
    save();
}
void DataManager::deleteTask(qint64 id){
    for(int i=0;i<m_tasks.size();i++)
        if(m_tasks[i].id==id){m_tasks.removeAt(i);break;}
    save();
}
Finances DataManager::finances(){return m_finances;}
void DataManager::addDepense(Depense d){
    d.id=QDateTime::currentMSecsSinceEpoch();
    if(d.date.isEmpty())d.date=QDate::currentDate().toString("yyyy-MM-dd");
    if(d.shared)m_finances.cagnotte-=d.amount;
    m_finances.depenses.prepend(d);save();
}
void DataManager::addCagnotte(double v){m_finances.cagnotte+=v;save();}
void DataManager::deleteDepense(qint64 id){
    for(int i=0;i<m_finances.depenses.size();i++)
        if(m_finances.depenses[i].id==id){
            if(m_finances.depenses[i].shared)m_finances.cagnotte+=m_finances.depenses[i].amount;
            m_finances.depenses.removeAt(i);break;}
    save();
}
QList<Abonnement> DataManager::abonnements(){return m_abos;}
void DataManager::addAbonnement(Abonnement a){a.id=QDateTime::currentMSecsSinceEpoch();m_abos.prepend(a);save();}
void DataManager::deleteAbonnement(qint64 id){
    for(int i=0;i<m_abos.size();i++)
        if(m_abos[i].id==id){m_abos.removeAt(i);break;}
    save();
}
QList<Recipe> DataManager::recipes(){return m_recipes;}
void DataManager::addRecipe(Recipe r){r.id=QDateTime::currentMSecsSinceEpoch();r.favorite=false;m_recipes.prepend(r);save();}
void DataManager::toggleFavorite(qint64 id){for(auto &r:m_recipes)if(r.id==id){r.favorite=!r.favorite;break;}save();}
void DataManager::deleteRecipe(qint64 id){
    for(int i=0;i<m_recipes.size();i++)
        if(m_recipes[i].id==id){m_recipes.removeAt(i);break;}
    save();
}

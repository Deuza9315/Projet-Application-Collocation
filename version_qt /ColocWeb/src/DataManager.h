#pragma once
#include <QObject>
#include <QList>
#include <QFile>
#include <QDir>
#include <QStandardPaths>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include "Models.h"

class DataManager : public QObject {
    Q_OBJECT
public:
    static DataManager& instance();
    bool   registerUser(const User &u);
    User*  loginUser(const QString &id, const QString &pwd);
    void   logout();
    User*  currentUser() { return m_cur; }
    void   updateProfile(const User &u);
    void   deleteAccount();
    QList<User>       foyerMembers();
    bool              inviteMember(const QString &code);
    bool              verifyFoyer(const QString &code);
    void              leaveFoyer();
    QList<Task>       tasks();
    void              addTask(Task t);
    void              toggleTask(qint64 id);
    void              deleteTask(qint64 id);
    Finances          finances();
    void              addDepense(Depense d);
    void              addCagnotte(double v);
    void              deleteDepense(qint64 id);
    QList<Abonnement> abonnements();
    void              addAbonnement(Abonnement a);
    void              deleteAbonnement(qint64 id);
    QList<Recipe>     recipes();
    void              addRecipe(Recipe r);
    void              toggleFavorite(qint64 id);
    void              deleteRecipe(qint64 id);
    static QString generateCode(int len=4);
private:
    explicit DataManager(QObject *p=nullptr);
    void load(); void save(); QString dataPath();
    QList<User> m_users; QList<Task> m_tasks;
    Finances m_finances; QList<Abonnement> m_abos; QList<Recipe> m_recipes;
    User* m_cur=nullptr; int m_idx=-1;
};

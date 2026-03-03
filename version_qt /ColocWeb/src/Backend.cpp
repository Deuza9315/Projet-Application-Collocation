#include "Backend.h"
#include <QDate>
#include <QJsonDocument>

Backend::Backend(QObject *parent) : QObject(parent) {}

QString Backend::ok(const QJsonObject &data) {
    QJsonObject r; r["ok"]=true;
    for(auto it=data.begin();it!=data.end();++it) r[it.key()]=it.value();
    return QJsonDocument(r).toJson(QJsonDocument::Compact);
}
QString Backend::err(const QString &msg) {
    return QJsonDocument(QJsonObject{{"ok",false},{"message",msg}}).toJson(QJsonDocument::Compact);
}

// ── AUTH ──────────────────────────────────────────────────────────────────────
QString Backend::login(const QString &id, const QString &pwd) {
    User *u = DataManager::instance().loginUser(id, pwd);
    if (!u) return err("Identifiants incorrects.");
    emit authChanged(true);
    return ok({{"user", u->toJson()}});
}

QString Backend::registerUser(const QString &prenom, const QString &nom,
                               const QString &email, const QString &tel,
                               const QString &pwd, const QString &foyer) {
    if (pwd.length() < 6) return err("Mot de passe trop court (6 car. min).");
    User u; u.prenom=prenom; u.nom=nom; u.email=email;
    u.tel=tel; u.password=pwd; u.avatar="";
    if (!DataManager::instance().registerUser(u)) return err("Cet email est déjà utilisé.");
    // Si foyer fourni, inviter
    if (!foyer.isEmpty()) DataManager::instance().inviteMember(foyer);
    User *logged = DataManager::instance().loginUser(email, pwd);
    if (!logged) return err("Erreur inattendue.");
    emit authChanged(true);
    return ok({{"user", logged->toJson()}, {"member", logged->member}});
}

void Backend::logout() {
    DataManager::instance().logout();
    emit authChanged(false);
}

QString Backend::currentUser() {
    User *u = DataManager::instance().currentUser();
    if (!u) return err("Non connecté");
    return ok({{"user", u->toJson()}});
}

QString Backend::updateProfile(const QString &json) {
    User *u = DataManager::instance().currentUser();
    if (!u) return err("Non connecté");
    QJsonObject d = QJsonDocument::fromJson(json.toUtf8()).object();
    User up = *u;
    if (d.contains("prenom") && !d["prenom"].toString().isEmpty()) up.prenom = d["prenom"].toString();
    if (d.contains("nom")    && !d["nom"].toString().isEmpty())    up.nom    = d["nom"].toString();
    if (d.contains("email")  && !d["email"].toString().isEmpty())  up.email  = d["email"].toString();
    if (d.contains("tel"))   up.tel      = d["tel"].toString();
    if (d.contains("avatar")) up.avatar  = d["avatar"].toString();
    if (d.contains("password") && !d["password"].toString().isEmpty()) up.password = d["password"].toString();
    DataManager::instance().updateProfile(up);
    emit dataChanged();
    return ok();
}

QString Backend::deleteAccount() {
    DataManager::instance().deleteAccount();
    emit authChanged(false);
    return ok();
}

// ── FOYER ─────────────────────────────────────────────────────────────────────
QString Backend::foyerMembers() {
    QJsonArray arr;
    for (auto &m : DataManager::instance().foyerMembers()) arr.append(m.toJson());
    return ok({{"members", arr}});
}

QString Backend::inviteMember(const QString &code) {
    if (!DataManager::instance().inviteMember(code)) return err("Membre introuvable.");
    emit dataChanged();
    return ok();
}

QString Backend::verifyFoyer(const QString &code) {
    if (!DataManager::instance().verifyFoyer(code)) return err("Code foyer invalide.");
    return ok();
}

QString Backend::leaveFoyer() {
    DataManager::instance().leaveFoyer();
    emit dataChanged();
    return ok();
}

// ── TASKS ─────────────────────────────────────────────────────────────────────
QString Backend::getTasks() {
    QJsonArray arr;
    for (auto &t : DataManager::instance().tasks()) arr.append(t.toJson());
    return ok({{"tasks", arr}});
}

QString Backend::addTask(const QString &titre, const QString &assignee,
                          const QString &date, const QString &priority) {
    Task t; t.titre=titre; t.assignee=assignee; t.date=date; t.priority=priority;
    DataManager::instance().addTask(t);
    emit dataChanged(); return getTasks();
}

QString Backend::toggleTask(double id) {
    DataManager::instance().toggleTask((qint64)id);
    emit dataChanged(); return getTasks();
}

QString Backend::deleteTask(double id) {
    DataManager::instance().deleteTask((qint64)id);
    emit dataChanged(); return getTasks();
}

// ── FINANCES ──────────────────────────────────────────────────────────────────
QString Backend::getFinances() {
    Finances f = DataManager::instance().finances();
    return ok({{"finances", f.toJson()}});
}

QString Backend::addDepense(const QString &label, double amount,
                             const QString &category, bool shared) {
    Depense d; d.label=label; d.amount=amount; d.category=category; d.shared=shared;
    User *u = DataManager::instance().currentUser(); if(u) d.paidBy=u->prenom;
    DataManager::instance().addDepense(d);
    emit dataChanged(); return getFinances();
}

QString Backend::addCagnotte(double amount) {
    DataManager::instance().addCagnotte(amount);
    emit dataChanged(); return getFinances();
}

QString Backend::deleteDepense(double id) {
    DataManager::instance().deleteDepense((qint64)id);
    emit dataChanged(); return getFinances();
}

// ── ABONNEMENTS ───────────────────────────────────────────────────────────────
QString Backend::getAbonnements() {
    QJsonArray arr;
    for (auto &a : DataManager::instance().abonnements()) arr.append(a.toJson());
    return ok({{"abonnements", arr}});
}

QString Backend::addAbonnement(const QString &name, double price,
                                const QString &category, const QString &renewDate) {
    Abonnement a; a.name=name; a.price=price; a.category=category; a.renewDate=renewDate;
    DataManager::instance().addAbonnement(a);
    emit dataChanged(); return getAbonnements();
}

QString Backend::deleteAbonnement(double id) {
    DataManager::instance().deleteAbonnement((qint64)id);
    emit dataChanged(); return getAbonnements();
}

// ── RECETTES ──────────────────────────────────────────────────────────────────
QString Backend::getRecipes() {
    QJsonArray arr;
    for (auto &r : DataManager::instance().recipes()) arr.append(r.toJson());
    return ok({{"recipes", arr}});
}

QString Backend::addRecipe(const QString &name, const QString &category,
                            int prepTime, int persons,
                            const QString &ingredients, const QString &steps) {
    Recipe r; r.name=name; r.category=category; r.prepTime=prepTime;
    r.persons=persons; r.ingredients=ingredients; r.steps=steps;
    DataManager::instance().addRecipe(r);
    emit dataChanged(); return getRecipes();
}

QString Backend::toggleFavorite(double id) {
    DataManager::instance().toggleFavorite((qint64)id);
    emit dataChanged(); return getRecipes();
}

QString Backend::deleteRecipe(double id) {
    DataManager::instance().deleteRecipe((qint64)id);
    emit dataChanged(); return getRecipes();
}

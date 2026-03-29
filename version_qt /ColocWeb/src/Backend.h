#pragma once
#include <QObject>
#include <QString>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include "DataManager.h"

// Backend est exposé au JavaScript via qt.webChannelTransport
// Toutes les méthodes Q_INVOKABLE sont appelables depuis le HTML
class Backend : public QObject {
    Q_OBJECT
public:
    explicit Backend(QObject *parent = nullptr);

    // Auth
    Q_INVOKABLE QString login(const QString &id, const QString &pwd);
    Q_INVOKABLE QString registerUser(const QString &prenom, const QString &nom,
                                     const QString &email, const QString &tel,
                                     const QString &pwd, const QString &foyer);
    Q_INVOKABLE void    logout();
    Q_INVOKABLE QString currentUser();
    Q_INVOKABLE QString updateProfile(const QString &json);
    Q_INVOKABLE QString deleteAccount();

    // Foyer
    Q_INVOKABLE QString foyerMembers();
    Q_INVOKABLE QString inviteMember(const QString &code);
    Q_INVOKABLE QString verifyFoyer(const QString &code);
    Q_INVOKABLE QString leaveFoyer();

    // Tasks
    Q_INVOKABLE QString getTasks();
    Q_INVOKABLE QString addTask(const QString &titre, const QString &assignee,
                                const QString &date,  const QString &priority);
    Q_INVOKABLE QString toggleTask(double id);
    Q_INVOKABLE QString deleteTask(double id);

    // Finances
    Q_INVOKABLE QString getFinances();
    Q_INVOKABLE QString addDepense(const QString &label, double amount,
                                   const QString &category, bool shared);
    Q_INVOKABLE QString addCagnotte(double amount);
    Q_INVOKABLE QString deleteDepense(double id);

    // Abonnements
    Q_INVOKABLE QString getAbonnements();
    Q_INVOKABLE QString addAbonnement(const QString &name, double price,
                                      const QString &category, const QString &renewDate);
    Q_INVOKABLE QString deleteAbonnement(double id);

    // Recettes
    Q_INVOKABLE QString getRecipes();
    Q_INVOKABLE QString addRecipe(const QString &name, const QString &category,
                                  int prepTime, int persons,
                                  const QString &ingredients, const QString &steps);
    Q_INVOKABLE QString toggleFavorite(double id);
    Q_INVOKABLE QString deleteRecipe(double id);

signals:
    void dataChanged();
    void authChanged(bool loggedIn);

private:
    QString ok(const QJsonObject &data = {});
    QString err(const QString &msg);
};

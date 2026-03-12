#pragma once
#include <QString>
#include <QList>
#include <QJsonObject>
#include <QJsonArray>

struct User {
    QString prenom,nom,email,password,tel,member,foyer,avatar;
    QJsonObject toJson() const {
        return {{"prenom",prenom},{"nom",nom},{"email",email},{"password",password},
                {"tel",tel},{"member",member},{"foyer",foyer},{"avatar",avatar}};
    }
    static User fromJson(const QJsonObject &o) {
        return {o["prenom"].toString(),o["nom"].toString(),o["email"].toString(),
                o["password"].toString(),o["tel"].toString(),o["member"].toString(),
                o["foyer"].toString(),o["avatar"].toString()};
    }
};

struct Task {
    qint64 id; QString titre,assignee,date,priority,status;
    QJsonObject toJson() const {
        return {{"id",id},{"titre",titre},{"assignee",assignee},
                {"date",date},{"priority",priority},{"status",status}};
    }
    static Task fromJson(const QJsonObject &o) {
        Task t; t.id=(qint64)o["id"].toDouble(); t.titre=o["titre"].toString();
        t.assignee=o["assignee"].toString(); t.date=o["date"].toString();
        t.priority=o["priority"].toString("medium");
        if (o.contains("status")) t.status=o["status"].toString("todo");
        else t.status = o["done"].toBool() ? "done" : "todo"; // migration
        return t;
    }
};

struct Depense {
    qint64 id; QString label,category,date,paidBy; double amount; bool shared;
    QJsonObject toJson() const {
        return {{"id",id},{"label",label},{"category",category},{"date",date},
                {"paidBy",paidBy},{"amount",amount},{"shared",shared}};
    }
    static Depense fromJson(const QJsonObject &o) {
        Depense d; d.id=(qint64)o["id"].toDouble(); d.label=o["label"].toString();
        d.category=o["category"].toString(); d.date=o["date"].toString();
        d.paidBy=o["paidBy"].toString(); d.amount=o["amount"].toDouble();
        d.shared=o["shared"].toBool(); return d;
    }
};

struct Finances {
    double cagnotte=0; QList<Depense> depenses;
    QJsonObject toJson() const {
        QJsonArray a; for(auto &d:depenses) a.append(d.toJson());
        return {{"cagnotte",cagnotte},{"depenses",a}};
    }
    static Finances fromJson(const QJsonObject &o) {
        Finances f; f.cagnotte=o["cagnotte"].toDouble();
        for(auto v:o["depenses"].toArray()) f.depenses.append(Depense::fromJson(v.toObject()));
        return f;
    }
};

struct Abonnement {
    qint64 id; QString name,category,renewDate; double price;
    QJsonObject toJson() const {
        return {{"id",id},{"name",name},{"category",category},{"renewDate",renewDate},{"price",price}};
    }
    static Abonnement fromJson(const QJsonObject &o) {
        Abonnement a; a.id=(qint64)o["id"].toDouble(); a.name=o["name"].toString();
        a.category=o["category"].toString(); a.renewDate=o["renewDate"].toString();
        a.price=o["price"].toDouble(); return a;
    }
};

struct Recipe {
    qint64 id; QString name,category,ingredients,steps;
    int prepTime=30,persons=4; bool favorite=false;
    QJsonObject toJson() const {
        return {{"id",id},{"name",name},{"category",category},{"ingredients",ingredients},
                {"steps",steps},{"prepTime",prepTime},{"persons",persons},{"favorite",favorite}};
    }
    static Recipe fromJson(const QJsonObject &o) {
        Recipe r; r.id=(qint64)o["id"].toDouble(); r.name=o["name"].toString();
        r.category=o["category"].toString(); r.ingredients=o["ingredients"].toString();
        r.steps=o["steps"].toString(); r.prepTime=o["prepTime"].toInt(30);
        r.persons=o["persons"].toInt(4); r.favorite=o["favorite"].toBool(); return r;
    }
};

package com.colocapp;

import android.content.Context;
import android.webkit.JavascriptInterface;
import org.json.JSONArray;
import org.json.JSONObject;
import java.util.List;

public class Backend {

    private final DataManager dm;

    public Backend(Context ctx) {
        dm = DataManager.getInstance(ctx);
    }

    private String ok(JSONObject data) {
        try {
            JSONObject r = new JSONObject();
            r.put("ok", true);
            if (data != null) {
                java.util.Iterator<String> keys = data.keys();
                while (keys.hasNext()) {
                    String k = keys.next();
                    r.put(k, data.get(k));
                }
            }
            return r.toString();
        } catch (Exception e) {
            return "{\"ok\":true}";
        }
    }

    private String err(String msg) {
        try {
            JSONObject r = new JSONObject();
            r.put("ok", false);
            r.put("message", msg);
            return r.toString();
        } catch (Exception e) {
            return "{\"ok\":false,\"message\":\"Error\"}";
        }
    }

    // ── Auth ─────────────────────────────────────────────────────────────────

    @JavascriptInterface
    public String login(String id, String pwd) {
        JSONObject u = dm.loginUser(id, pwd);
        if (u == null) return err("Identifiants incorrects.");
        try {
            JSONObject d = new JSONObject();
            d.put("user", u);
            return ok(d);
        } catch (Exception e) {
            return err("Erreur inattendue.");
        }
    }

    @JavascriptInterface
    public String registerUser(String prenom, String nom, String email,
                               String tel, String pwd, String foyer) {
        if (pwd.length() < 6) return err("Mot de passe trop court (6 car. min).");
        if (!dm.registerUser(prenom, nom, email, tel, pwd))
            return err("Cet email est déjà utilisé.");
        if (foyer != null && !foyer.isEmpty()) dm.inviteMember(foyer);
        JSONObject logged = dm.loginUser(email, pwd);
        if (logged == null) return err("Erreur inattendue.");
        try {
            JSONObject d = new JSONObject();
            d.put("user", logged);
            d.put("member", logged.optString("member"));
            return ok(d);
        } catch (Exception e) {
            return err("Erreur inattendue.");
        }
    }

    @JavascriptInterface
    public void logout() {
        dm.logout();
    }

    @JavascriptInterface
    public String currentUser() {
        JSONObject u = dm.currentUser();
        if (u == null) return err("Non connecté");
        try {
            JSONObject d = new JSONObject();
            d.put("user", u);
            return ok(d);
        } catch (Exception e) {
            return err("Erreur.");
        }
    }

    @JavascriptInterface
    public String updateProfile(String json) {
        JSONObject u = dm.currentUser();
        if (u == null) return err("Non connecté");
        try {
            JSONObject data = new JSONObject(json);
            dm.updateProfile(data);
            return ok(null);
        } catch (Exception e) {
            return err("Erreur.");
        }
    }

    @JavascriptInterface
    public String deleteAccount() {
        dm.deleteAccount();
        return ok(null);
    }

    // ── Foyer ────────────────────────────────────────────────────────────────

    @JavascriptInterface
    public String foyerMembers() {
        try {
            JSONArray arr = new JSONArray();
            for (JSONObject m : dm.foyerMembers()) arr.put(m);
            JSONObject d = new JSONObject();
            d.put("members", arr);
            return ok(d);
        } catch (Exception e) {
            return err("Erreur.");
        }
    }

    @JavascriptInterface
    public String inviteMember(String code) {
        if (!dm.inviteMember(code)) return err("Membre introuvable.");
        return ok(null);
    }

    @JavascriptInterface
    public String verifyFoyer(String code) {
        if (!dm.verifyFoyer(code)) return err("Code foyer invalide.");
        return ok(null);
    }

    @JavascriptInterface
    public String leaveFoyer() {
        dm.leaveFoyer();
        return ok(null);
    }

    // ── Tasks ────────────────────────────────────────────────────────────────

    @JavascriptInterface
    public String getTasks() {
        try {
            JSONArray arr = new JSONArray();
            for (JSONObject t : dm.getTasks()) arr.put(t);
            JSONObject d = new JSONObject();
            d.put("tasks", arr);
            return ok(d);
        } catch (Exception e) {
            return err("Erreur.");
        }
    }

    @JavascriptInterface
    public String addTask(String titre, String assignee, String date, String priority) {
        dm.addTask(titre, assignee, date, priority);
        return getTasks();
    }

    @JavascriptInterface
    public String toggleTask(double id) {
        dm.toggleTask((long) id);
        return getTasks();
    }

    @JavascriptInterface
    public String deleteTask(double id) {
        dm.deleteTask((long) id);
        return getTasks();
    }

    // ── Finances ─────────────────────────────────────────────────────────────

    @JavascriptInterface
    public String getFinances() {
        try {
            JSONObject f = dm.getFinances();
            JSONObject d = new JSONObject();
            d.put("finances", f);
            return ok(d);
        } catch (Exception e) {
            return err("Erreur.");
        }
    }

    @JavascriptInterface
    public String addDepense(String label, double amount, String category, boolean shared) {
        dm.addDepense(label, amount, category, shared);
        return getFinances();
    }

    @JavascriptInterface
    public String addCagnotte(double amount) {
        dm.addCagnotte(amount);
        return getFinances();
    }

    @JavascriptInterface
    public String deleteDepense(double id) {
        dm.deleteDepense((long) id);
        return getFinances();
    }

    // ── Abonnements ──────────────────────────────────────────────────────────

    @JavascriptInterface
    public String getAbonnements() {
        try {
            JSONArray arr = new JSONArray();
            for (JSONObject a : dm.getAbonnements()) arr.put(a);
            JSONObject d = new JSONObject();
            d.put("abonnements", arr);
            return ok(d);
        } catch (Exception e) {
            return err("Erreur.");
        }
    }

    @JavascriptInterface
    public String addAbonnement(String name, double price, String category, String renewDate) {
        dm.addAbonnement(name, price, category, renewDate);
        return getAbonnements();
    }

    @JavascriptInterface
    public String deleteAbonnement(double id) {
        dm.deleteAbonnement((long) id);
        return getAbonnements();
    }

    // ── Recettes ─────────────────────────────────────────────────────────────

    @JavascriptInterface
    public String getRecipes() {
        try {
            JSONArray arr = new JSONArray();
            for (JSONObject r : dm.getRecipes()) arr.put(r);
            JSONObject d = new JSONObject();
            d.put("recipes", arr);
            return ok(d);
        } catch (Exception e) {
            return err("Erreur.");
        }
    }

    @JavascriptInterface
    public String addRecipe(String name, String category, int prepTime, int persons,
                            String ingredients, String steps) {
        dm.addRecipe(name, category, prepTime, persons, ingredients, steps);
        return getRecipes();
    }

    @JavascriptInterface
    public String toggleFavorite(double id) {
        dm.toggleFavorite((long) id);
        return getRecipes();
    }

    @JavascriptInterface
    public String deleteRecipe(double id) {
        dm.deleteRecipe((long) id);
        return getRecipes();
    }
}

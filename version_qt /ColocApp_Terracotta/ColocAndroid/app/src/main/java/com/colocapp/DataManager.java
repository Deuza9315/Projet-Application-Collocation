package com.colocapp;

import android.content.Context;
import org.json.JSONArray;
import org.json.JSONObject;
import java.io.*;
import java.util.ArrayList;
import java.util.List;
import java.util.Random;

public class DataManager {

    private static DataManager instance;
    private final Context context;

    private List<JSONObject> users = new ArrayList<>();
    private List<JSONObject> tasks = new ArrayList<>();
    private List<JSONObject> abos = new ArrayList<>();
    private List<JSONObject> recipes = new ArrayList<>();
    private double cagnotte = 0;
    private List<JSONObject> depenses = new ArrayList<>();

    private JSONObject currentUser = null;
    private int currentIndex = -1;

    private DataManager(Context ctx) {
        this.context = ctx.getApplicationContext();
        load();
    }

    public static synchronized DataManager getInstance(Context ctx) {
        if (instance == null) instance = new DataManager(ctx);
        return instance;
    }

    // ── Persistence ──────────────────────────────────────────────────────────

    private File dataFile() {
        return new File(context.getFilesDir(), "data.json");
    }

    private synchronized void load() {
        File f = dataFile();
        if (!f.exists()) { save(); return; }
        try {
            BufferedReader reader = new BufferedReader(new FileReader(f));
            StringBuilder sb = new StringBuilder();
            String line;
            while ((line = reader.readLine()) != null) sb.append(line);
            reader.close();

            JSONObject root = new JSONObject(sb.toString());
            users = jsonArrayToList(root.optJSONArray("users"));
            tasks = jsonArrayToList(root.optJSONArray("tasks"));
            abos = jsonArrayToList(root.optJSONArray("abos"));
            recipes = jsonArrayToList(root.optJSONArray("recipes"));

            JSONObject fin = root.optJSONObject("finances");
            if (fin != null) {
                cagnotte = fin.optDouble("cagnotte", 0);
                depenses = jsonArrayToList(fin.optJSONArray("depenses"));
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    private synchronized void save() {
        try {
            JSONObject root = new JSONObject();
            root.put("users", listToJsonArray(users));
            root.put("tasks", listToJsonArray(tasks));
            root.put("abos", listToJsonArray(abos));
            root.put("recipes", listToJsonArray(recipes));

            JSONObject fin = new JSONObject();
            fin.put("cagnotte", cagnotte);
            fin.put("depenses", listToJsonArray(depenses));
            root.put("finances", fin);

            FileWriter writer = new FileWriter(dataFile());
            writer.write(root.toString());
            writer.close();
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    // ── Auth ─────────────────────────────────────────────────────────────────

    public synchronized boolean registerUser(String prenom, String nom, String email,
                                             String tel, String pwd) {
        for (JSONObject u : users) {
            if (email.equals(u.optString("email"))) return false;
        }
        try {
            JSONObject u = new JSONObject();
            u.put("prenom", prenom);
            u.put("nom", nom);
            u.put("email", email);
            u.put("tel", tel);
            u.put("password", pwd);
            u.put("avatar", "");
            String code;
            do { code = generateCode(4); } while (memberExists(code));
            u.put("member", code);
            u.put("foyer", code);
            users.add(u);
            save();
            return true;
        } catch (Exception e) {
            return false;
        }
    }

    public synchronized JSONObject loginUser(String id, String pwd) {
        for (int i = 0; i < users.size(); i++) {
            JSONObject u = users.get(i);
            if ((id.equals(u.optString("email")) || id.equals(u.optString("member")))
                    && pwd.equals(u.optString("password"))) {
                currentIndex = i;
                currentUser = u;
                return u;
            }
        }
        return null;
    }

    public synchronized void logout() {
        currentUser = null;
        currentIndex = -1;
    }

    public synchronized JSONObject currentUser() {
        return currentUser;
    }

    public synchronized void updateProfile(JSONObject data) {
        if (currentIndex < 0) return;
        try {
            JSONObject u = users.get(currentIndex);
            if (data.has("prenom") && !data.optString("prenom").isEmpty())
                u.put("prenom", data.getString("prenom"));
            if (data.has("nom") && !data.optString("nom").isEmpty())
                u.put("nom", data.getString("nom"));
            if (data.has("email") && !data.optString("email").isEmpty())
                u.put("email", data.getString("email"));
            if (data.has("tel")) u.put("tel", data.getString("tel"));
            if (data.has("avatar")) u.put("avatar", data.getString("avatar"));
            if (data.has("password") && !data.optString("password").isEmpty())
                u.put("password", data.getString("password"));
            currentUser = u;
            save();
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    public synchronized void deleteAccount() {
        if (currentIndex < 0) return;
        users.remove(currentIndex);
        currentUser = null;
        currentIndex = -1;
        save();
    }

    // ── Foyer ────────────────────────────────────────────────────────────────

    public synchronized List<JSONObject> foyerMembers() {
        List<JSONObject> result = new ArrayList<>();
        if (currentUser == null) return result;
        String foyer = currentUser.optString("foyer");
        for (JSONObject u : users) {
            if (foyer.equals(u.optString("foyer")) || foyer.equals(u.optString("member"))) {
                result.add(u);
            }
        }
        return result;
    }

    public synchronized boolean inviteMember(String code) {
        if (currentUser == null) return false;
        String foyer = currentUser.optString("foyer");
        for (JSONObject u : users) {
            if (code.equals(u.optString("member"))) {
                try { u.put("foyer", foyer); } catch (Exception ignored) {}
                save();
                return true;
            }
        }
        return false;
    }

    public synchronized boolean verifyFoyer(String code) {
        for (JSONObject u : users) {
            if (code.equals(u.optString("member"))) return true;
        }
        return false;
    }

    public synchronized void leaveFoyer() {
        if (currentIndex < 0) return;
        try {
            JSONObject u = users.get(currentIndex);
            u.put("foyer", u.optString("member"));
            currentUser = u;
            save();
        } catch (Exception ignored) {}
    }

    // ── Tasks ────────────────────────────────────────────────────────────────

    public synchronized List<JSONObject> getTasks() { return new ArrayList<>(tasks); }

    public synchronized void addTask(String titre, String assignee, String date, String priority) {
        try {
            JSONObject t = new JSONObject();
            t.put("id", System.currentTimeMillis());
            t.put("titre", titre);
            t.put("assignee", assignee);
            t.put("date", date.isEmpty() ? todayStr() : date);
            t.put("priority", priority);
            t.put("status", "todo");
            tasks.add(0, t);
            save();
        } catch (Exception ignored) {}
    }

    public synchronized void toggleTask(long id) {
        for (JSONObject t : tasks) {
            if (t.optLong("id") == id) {
                try {
                    String s = t.optString("status", "todo");
                    if ("todo".equals(s)) t.put("status", "inprogress");
                    else if ("inprogress".equals(s)) t.put("status", "done");
                    else t.put("status", "todo");
                } catch (Exception ignored) {}
                break;
            }
        }
        save();
    }

    public synchronized void deleteTask(long id) {
        for (int i = 0; i < tasks.size(); i++) {
            if (tasks.get(i).optLong("id") == id) { tasks.remove(i); break; }
        }
        save();
    }

    // ── Finances ─────────────────────────────────────────────────────────────

    public synchronized JSONObject getFinances() {
        try {
            JSONObject f = new JSONObject();
            f.put("cagnotte", cagnotte);
            f.put("depenses", listToJsonArray(depenses));
            return f;
        } catch (Exception e) {
            return new JSONObject();
        }
    }

    public synchronized void addDepense(String label, double amount, String category, boolean shared) {
        try {
            JSONObject d = new JSONObject();
            d.put("id", System.currentTimeMillis());
            d.put("label", label);
            d.put("amount", amount);
            d.put("category", category);
            d.put("date", todayStr());
            d.put("shared", shared);
            d.put("paidBy", currentUser != null ? currentUser.optString("prenom") : "");
            if (shared) cagnotte -= amount;
            depenses.add(0, d);
            save();
        } catch (Exception ignored) {}
    }

    public synchronized void addCagnotte(double v) {
        cagnotte += v;
        save();
    }

    public synchronized void deleteDepense(long id) {
        for (int i = 0; i < depenses.size(); i++) {
            JSONObject d = depenses.get(i);
            if (d.optLong("id") == id) {
                if (d.optBoolean("shared")) cagnotte += d.optDouble("amount");
                depenses.remove(i);
                break;
            }
        }
        save();
    }

    // ── Abonnements ──────────────────────────────────────────────────────────

    public synchronized List<JSONObject> getAbonnements() { return new ArrayList<>(abos); }

    public synchronized void addAbonnement(String name, double price, String category, String renewDate) {
        try {
            JSONObject a = new JSONObject();
            a.put("id", System.currentTimeMillis());
            a.put("name", name);
            a.put("price", price);
            a.put("category", category);
            a.put("renewDate", renewDate);
            abos.add(0, a);
            save();
        } catch (Exception ignored) {}
    }

    public synchronized void deleteAbonnement(long id) {
        for (int i = 0; i < abos.size(); i++) {
            if (abos.get(i).optLong("id") == id) { abos.remove(i); break; }
        }
        save();
    }

    // ── Recettes ─────────────────────────────────────────────────────────────

    public synchronized List<JSONObject> getRecipes() { return new ArrayList<>(recipes); }

    public synchronized void addRecipe(String name, String category, int prepTime, int persons,
                                       String ingredients, String steps) {
        try {
            JSONObject r = new JSONObject();
            r.put("id", System.currentTimeMillis());
            r.put("name", name);
            r.put("category", category);
            r.put("prepTime", prepTime);
            r.put("persons", persons);
            r.put("ingredients", ingredients);
            r.put("steps", steps);
            r.put("favorite", false);
            recipes.add(0, r);
            save();
        } catch (Exception ignored) {}
    }

    public synchronized void toggleFavorite(long id) {
        for (JSONObject r : recipes) {
            if (r.optLong("id") == id) {
                try { r.put("favorite", !r.optBoolean("favorite")); } catch (Exception ignored) {}
                break;
            }
        }
        save();
    }

    public synchronized void deleteRecipe(long id) {
        for (int i = 0; i < recipes.size(); i++) {
            if (recipes.get(i).optLong("id") == id) { recipes.remove(i); break; }
        }
        save();
    }

    // ── Helpers ──────────────────────────────────────────────────────────────

    private boolean memberExists(String code) {
        for (JSONObject u : users) if (code.equals(u.optString("member"))) return true;
        return false;
    }

    private static final String CHARS = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
    private static final Random random = new Random();

    public static String generateCode(int len) {
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < len; i++) sb.append(CHARS.charAt(random.nextInt(CHARS.length())));
        return sb.toString();
    }

    private String todayStr() {
        java.text.SimpleDateFormat sdf = new java.text.SimpleDateFormat("yyyy-MM-dd", java.util.Locale.FRANCE);
        return sdf.format(new java.util.Date());
    }

    private List<JSONObject> jsonArrayToList(JSONArray arr) {
        List<JSONObject> list = new ArrayList<>();
        if (arr == null) return list;
        for (int i = 0; i < arr.length(); i++) {
            JSONObject o = arr.optJSONObject(i);
            if (o != null) list.add(o);
        }
        return list;
    }

    private JSONArray listToJsonArray(List<JSONObject> list) {
        JSONArray arr = new JSONArray();
        for (JSONObject o : list) arr.put(o);
        return arr;
    }
}

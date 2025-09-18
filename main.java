// Main.java
// Course Management System (Java, arrays only, file persistence)

import java.io.*;
import java.util.*;

public class Main {
    static final int MAX_COURSES = 1000;
    static String[] courseIds = new String[MAX_COURSES];
    static String[] titles = new String[MAX_COURSES];
    static int[] creditHours = new int[MAX_COURSES];
    static int courseCount = 0;

    static final String COURSES_FILE = "courses.txt";
    static final String USERS_FILE = "users.txt";

    // Utility
    static String trim(String s) {
        return (s == null) ? "" : s.trim();
    }

    static boolean fileExists(String filename) {
        File f = new File(filename);
        return f.exists() && f.isFile();
    }

    // === Persistence ===
    static void loadCourses() {
        courseCount = 0;
        if (!fileExists(COURSES_FILE)) return;
        try (BufferedReader br = new BufferedReader(new FileReader(COURSES_FILE))) {
            String line;
            while ((line = br.readLine()) != null && courseCount < MAX_COURSES) {
                String[] parts = line.split("\\|");
                if (parts.length == 3) {
                    courseIds[courseCount] = trim(parts[0]);
                    titles[courseCount] = trim(parts[1]);
                    try {
                        creditHours[courseCount] = Integer.parseInt(trim(parts[2]));
                    } catch (Exception e) {
                        creditHours[courseCount] = 0;
                    }
                    if (!courseIds[courseCount].isEmpty()) {
                        courseCount++;
                    }
                }
            }
        } catch (Exception e) {
            System.out.println("Error loading courses: " + e.getMessage());
        }
    }

    static void saveCourses() {
        try (PrintWriter pw = new PrintWriter(new FileWriter(COURSES_FILE))) {
            for (int i = 0; i < courseCount; i++) {
                pw.println(courseIds[i] + "|" + titles[i] + "|" + creditHours[i]);
            }
        } catch (Exception e) {
            System.out.println("Error saving courses: " + e.getMessage());
        }
    }

    // === User handling ===
    static boolean registerUser(String username, String password) {
        try {
            if (!fileExists(USERS_FILE)) {
                new PrintWriter(new FileWriter(USERS_FILE)).close();
            }
            try (BufferedReader br = new BufferedReader(new FileReader(USERS_FILE))) {
                String line;
                while ((line = br.readLine()) != null) {
                    String[] parts = line.split("\\|");
                    if (parts.length == 2 && trim(parts[0]).equals(username)) {
                        return false; // duplicate
                    }
                }
            }
            try (PrintWriter pw = new PrintWriter(new FileWriter(USERS_FILE, true))) {
                pw.println(username + "|" + password);
            }
            return true;
        } catch (Exception e) {
            return false;
        }
    }

    static boolean loginUser(String username, String password) {
        if (!fileExists(USERS_FILE)) return false;
        try (BufferedReader br = new BufferedReader(new FileReader(USERS_FILE))) {
            String line;
            while ((line = br.readLine()) != null) {
                String[] parts = line.split("\\|");
                if (parts.length == 2) {
                    if (trim(parts[0]).equals(username) && trim(parts[1]).equals(password)) {
                        return true;
                    }
                }
            }
        } catch (Exception e) {
            return false;
        }
        return false;
    }

    // === Course operations ===
    static int findCourseIndexById(String id) {
        for (int i = 0; i < courseCount; i++) {
            if (courseIds[i].equals(id)) return i;
        }
        return -1;
    }

    static boolean addCourse(String id, String title, int credits) {
        if (courseCount >= MAX_COURSES) return false;
        if (id.isEmpty() || title.isEmpty() || credits < 1 || credits > 6) return false;
        if (findCourseIndexById(id) != -1) return false;
        courseIds[courseCount] = id;
        titles[courseCount] = title;
        creditHours[courseCount] = credits;
        courseCount++;
        saveCourses();
        return true;
    }

    static boolean deleteCourse(String id) {
        int idx = findCourseIndexById(id);
        if (idx == -1) return false;
        for (int i = idx; i < courseCount - 1; i++) {
            courseIds[i] = courseIds[i+1];
            titles[i] = titles[i+1];
            creditHours[i] = creditHours[i+1];
        }
        courseCount--;
        saveCourses();
        return true;
    }

    static void listAllCourses() {
        if (courseCount == 0) {
            System.out.println("No courses available.");
            return;
        }
        System.out.println("Course ID\tTitle\t\tCredit Hours");
        for (int i = 0; i < courseCount; i++) {
            System.out.println(courseIds[i] + "\t" + titles[i] + "\t" + creditHours[i]);
        }
    }

    static void searchCourse(String query) {
        boolean found = false;
        String q = query.toLowerCase();
        for (int i = 0; i < courseCount; i++) {
            if (courseIds[i].toLowerCase().contains(q) || titles[i].toLowerCase().contains(q)) {
                if (!found) {
                    System.out.println("Search results:");
                    System.out.println("Course ID\tTitle\t\tCredit Hours");
                }
                System.out.println(courseIds[i] + "\t" + titles[i] + "\t" + creditHours[i]);
                found = true;
            }
        }
        if (!found) System.out.println("No course found.");
    }

    static boolean updateCourse(String id, String newTitle, int newCredits) {
        int idx = findCourseIndexById(id);
        if (idx == -1) return false;
        if (!newTitle.isEmpty()) titles[idx] = newTitle;
        if (newCredits >= 1 && newCredits <= 6) creditHours[idx] = newCredits;
        saveCourses();
        return true;
    }

    // === Input helpers ===
    static String readLine(Scanner sc, String prompt) {
        System.out.print(prompt);
        return trim(sc.nextLine());
    }

    static int readIntInRange(Scanner sc, String prompt, int minv, int maxv) {
        while (true) {
            System.out.print(prompt);
            String s = sc.nextLine().trim();
            try {
                int v = Integer.parseInt(s);
                if (v >= minv && v <= maxv) return v;
            } catch (Exception e) { }
            System.out.println("Enter a number between " + minv + " and " + maxv + ".");
        }
    }

    // === Menus ===
    static void courseMenu(Scanner sc, String username) {
        while (true) {
            System.out.println("\n--- Course Menu ---");
            System.out.println("1. Add Course");
            System.out.println("2. Delete Course");
            System.out.println("3. Search Course");
            System.out.println("4. Update Course");
            System.out.println("5. List All Courses");
            System.out.println("6. Logout");
            System.out.print("Select option: ");
            String opt = sc.nextLine().trim();
            if (opt.equals("1")) {
                String id = readLine(sc, "Enter course ID: ");
                String title = readLine(sc, "Enter title: ");
                int cr = readIntInRange(sc, "Enter credit hours (1-6): ", 1, 6);
                if (addCourse(id, title, cr)) System.out.println("Course added.");
                else System.out.println("Failed to add course.");
            } else if (opt.equals("2")) {
                String id = readLine(sc, "Enter course ID to delete: ");
                if (deleteCourse(id)) System.out.println("Deleted.");
                else System.out.println("Not found.");
            } else if (opt.equals("3")) {
                String q = readLine(sc, "Search by ID/title: ");
                searchCourse(q);
            } else if (opt.equals("4")) {
                String id = readLine(sc, "Enter course ID to update: ");
                int idx = findCourseIndexById(id);
                if (idx == -1) {
                    System.out.println("Course not found.");
                } else {
                    String newTitle = readLine(sc, "New title (leave blank to keep): ");
                    String crStr = readLine(sc, "New credit hours (leave blank to keep): ");
                    int newCr = creditHours[idx];
                    if (!crStr.isEmpty()) {
                        try {
                            int tmp = Integer.parseInt(crStr);
                            if (tmp >= 1 && tmp <= 6) newCr = tmp;
                            else { System.out.println("Invalid hours."); continue; }
                        } catch (Exception e) { System.out.println("Invalid input."); continue; }
                    }
                    if (updateCourse(id, newTitle, newCr)) System.out.println("Updated.");
                    else System.out.println("Update failed.");
                }
            } else if (opt.equals("5")) {
                listAllCourses();
            } else if (opt.equals("6")) {
                break;
            } else {
                System.out.println("Invalid option.");
            }
        }
    }

    public static void main(String[] args) {
        loadCourses();
        Scanner sc = new Scanner(System.in);
        while (true) {
            System.out.println("\n=== Course Management System ===");
            System.out.println("1. Register");
            System.out.println("2. Login");
            System.out.println("3. Exit");
            System.out.print("Select option: ");
            String opt = sc.nextLine().trim();
            if (opt.equals("1")) {
                String user = readLine(sc, "Choose username: ");
                String pass = readLine(sc, "Choose password: ");
                if (registerUser(user, pass)) System.out.println("Registered successfully.");
                else System.out.println("Registration failed (duplicate?).");
            } else if (opt.equals("2")) {
                String user = readLine(sc, "Username: ");
                String pass = readLine(sc, "Password: ");
                if (loginUser(user, pass)) {
                    System.out.println("Login success. Welcome " + user);
                    courseMenu(sc, user);
                } else {
                    System.out.println("Invalid credentials.");
                }
            } else if (opt.equals("3")) {
                System.out.println("Exiting...");
                break;
            } else {
                System.out.println("Invalid option.");
            }
        }
        sc.close();
    }
}

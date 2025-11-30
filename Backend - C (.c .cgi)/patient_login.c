#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 5

struct User {
    char username[50];
    char password[50];
};

struct User patients[MAX_USERS] = {
    {"patient1", "patpass1"},
    {"patient2", "patpass2"},
    {"patient3", "patpass3"},
    {"patient4", "patpass4"},
    {"patient5", "patpass5"}
};

int main() {
    char *data = getenv("CONTENT_LENGTH");
    if (data == NULL) {
        printf("Content-type: text/html\n\n");
        printf("<html><body><h1>Error: No data received</h1></body></html>");
        return 1;
    }

    int len = atoi(data);
    char *postdata = malloc(len + 1);
    fread(postdata, 1, len, stdin);
    postdata[len] = '\0';

    char username[50] = "";
    char password[50] = "";
    sscanf(postdata, "username=%49[^&]&password=%49s", username, password);

    int success = 0;
    int user_index = -1;
    for (int i = 0; i < MAX_USERS; i++) {
        if (strcmp(username, patients[i].username) == 0 && strcmp(password, patients[i].password) == 0) {
            success = 1;
            user_index = i + 1;
            break;
        }
    }

    if (success) {
        printf("Content-type: text/html\n");
        printf("Location: /patient%d.html\n\n", user_index);
    } else {
        printf("Content-type: text/html\n\n");
        printf("<html><head><title>Login Failed</title><link rel='stylesheet' href='/styles.css'></head><body>");
        printf("<div class='ambulance-bar'><img src='https://picsum.photos/30/30?random=10' alt='Ambulance Icon' class='ambulance-icon'><span>Call Ambulance: 3428974348</span></div>");
        printf("<header><div class='nav-container'><div class='hospital-name'>City Hospital</div><nav><a href='/index.html'>Home</a><a href='/contact.html'>Contact Us</a><div class='dropdown'><a href='#' class='dropbtn'>Login</a><div class='dropdown-content'><a href='/patient_login.html'>Patient Login</a><a href='/doctor_login.html'>Doctor Login</a></div></div></nav></div></header>");
        printf("<main><section class='login'><h2>Login Failed</h2><p>Invalid username or password.</p><a href='/patient_login.html'>Try Again</a></section></main>");
        printf("<footer><p>&copy; 2023 City Hospital.</p></footer></body></html>");
    }

    free(postdata);
    return 0;
}
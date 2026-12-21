Integrated Algorithm – Password Security and User Authentication System

Step 1: Start the program.

Step 2: Initialize the system by defining the maximum number of users as 50 and the maximum login attempts as 3.

Step 3: Initialize the random number generator and load previously registered user details from the "users.txt" file into the user array.

Step 4: Display the main menu with the following options:

1. User Registration
2. User Login
3. Check Password Strength
4. View Login History
5. Account Status
6. Admin Login Report
7. Exit

Step 5: Read the user's choice and validate the input.

Step 6: Perform the operation according to the selected menu option:

A. User Registration

- Read the username and password.
- Check whether the username is empty or already registered.
- Check whether the password contains at least 6 characters.
- Generate a salt value for the user.
- Calculate the password hash using the password and salt.
- Store the username, hashed password, salt, failed login count and account status in the user structure.
- Save the registered user details into "users.txt".
- Evaluate and display the password strength as Weak, Medium or Strong.

B. User Login and Authentication

- Read the username and search for the registered user using recursive searching.
- If the username is not found, display an error message and record the failed login attempt.
- Check whether the account is locked.
- If the account is locked, deny login access and record the blocked attempt.
- Otherwise, read the password and calculate its hash using the stored salt.
- Compare the calculated hash with the stored password hash.
- If both hashes match, reset the failed attempt counter to zero, display login success and record the successful login.
- Otherwise, increment the failed attempt counter and record the unsuccessful login.
- If the failed attempt count reaches 3, lock the account.
- Save the updated user details.

C. Password Strength Checking

- Read the password entered by the user.
- Check for uppercase letters, lowercase letters, digits and special characters.
- Evaluate the password based on its length and character combinations.
- Display the password strength as Weak, Medium or Strong.
- Display password improvement suggestions.

D. View Login History

- Open the "login_history.txt" file in read mode.
- Read and display all recorded login activities.
- Display a message if no login history is available.
- Close the file.

E. Account Status

- Read the username.
- Search for the corresponding user in the user array.
- If the user does not exist, display an error message.
- Otherwise, display the username, account status (Active or Locked) and failed login attempts.

F. Admin Login Report

- Request the administrator password.
- Verify the entered password against the predefined admin password.
- If authentication fails, display an access denied message.
- Otherwise, calculate and display the total number of registered users, active accounts and locked accounts.
- Display the registered usernames and their account statuses.
- Inform the administrator about the login history file.

Step 7: After completing the selected operation, return to the main menu.

Step 8: Repeat Steps 5–7 until the user selects the Exit option.

Step 9: Save the user details into "users.txt" and display the exit message.

Step 10: Stop the program.
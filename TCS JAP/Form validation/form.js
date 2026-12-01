
const form = document.getElementById("registerForm");

form.addEventListener("submit", function(event) {

    event.preventDefault();

    // Get input values
    const name = document.getElementById("name").value.trim();
    const email = document.getElementById("email").value.trim();
    const password = document.getElementById("password").value;
    const confirmPassword =
        document.getElementById("confirmPassword").value;

    const message = document.getElementById("message");

    // Check empty fields
    if (!name || !email || !password || !confirmPassword) {
        showMessage("All fields are required!", false);
        return;
    }

    // Check email format
    const emailPattern =
        /^[^\s@]+@[^\s@]+\.[^\s@]+$/;

    if (!emailPattern.test(email)) {
        showMessage("Please enter a valid email!", false);
        return;
    }

    // Check password strength
    const passwordPattern =
        /^(?=.*[a-z])(?=.*[A-Z])(?=.*\d)(?=.*[@$!%*?&]).{8,}$/;

    if (!passwordPattern.test(password)) {
        showMessage(
            "Password must contain 8 characters, uppercase, lowercase, number and special character!",
            false
        );
        return;
    }

    // Check password confirmation
    if (password !== confirmPassword) {
        showMessage("Passwords do not match!", false);
        return;
    }

    showMessage("Registration successful!", true);

    form.reset();

});

// Display validation message
function showMessage(text, success) {

    const message = document.getElementById("message");

    message.textContent = text;

    message.className = success ? "success" : "error";

}


const readline = require("readline");

const rl = readline.createInterface({
    input: process.stdin,
    output: process.stdout
});

let tasks = [];

function showMenu() {
    console.log("\n===== TO-DO LIST =====");
    console.log("1. Add Task");
    console.log("2. List Tasks");
    console.log("3. Mark Task as Complete");
    console.log("4. Exit");

    rl.question("Enter your choice: ", function(choice) {

        switch (choice) {
            case "1":
                addTask();
                break;

            case "2":
                listTasks();
                break;

            case "3":
                completeTask();
                break;

            case "4":
                console.log("Thank you!");
                rl.close();
                break;

            default:
                console.log("Invalid choice!");
                showMenu();
        }
    });
}

// Add a new task
function addTask() {
    rl.question("Enter task name: ", function(name) {

        let task = {
            name: name,
            completed: false
        };

        tasks.push(task);

        console.log("Task added successfully!");
        showMenu();
    });
}

// Display all tasks
function listTasks() {

    console.log("\n===== YOUR TASKS =====");

    if (tasks.length === 0) {
        console.log("No tasks available.");
    } else {
        tasks.forEach(function(task, index) {

            let status = task.completed ? "Completed" : "Pending";

            console.log(
                (index + 1) + ". " + task.name + " - " + status
            );
        });
    }

    showMenu();
}

// Mark a task as complete
function completeTask() {

    listTasksForCompletion();
}

function listTasksForCompletion() {

    if (tasks.length === 0) {
        console.log("No tasks available.");
        showMenu();
        return;
    }

    listTasksDisplay();

    rl.question("Enter task number to complete: ", function(number) {

        let index = parseInt(number) - 1;

        if (index >= 0 && index < tasks.length) {
            tasks[index].completed = true;
            console.log("Task marked as completed!");
        } else {
            console.log("Invalid task number!");
        }

        showMenu();
    });
}

function listTasksDisplay() {
    console.log("\n===== YOUR TASKS =====");

    tasks.forEach(function(task, index) {
        console.log((index + 1) + ". " + task.name);
    });
}

showMenu();

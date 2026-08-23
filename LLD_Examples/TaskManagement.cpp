#include <iostream>
#include <ctime>
#include <iomanip>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <algorithm>
#include <cctype>
using namespace std;

/*
Design Task Management system:

Requirements :
- Task can have : Title, description, owner, assignee, createdAt, completedAt
- User should able to create, update and delete task
- One task can only be assign to one user, but one user can have multiple tasks
- User should be able to assign task to other user
- Task can also have priority : LOW, MEDIUM, HIGH
- Status of task can be : PENDING, IN_PROGRESS, DONE
- User should able to view their completed task history
- Make sure to handle data consistency and concurrency
- Serching and filtering tasks based on priority, current status, assignee or given input text
- If task is completed after due date it should be marked as overdue

*/

enum class TaskStatus
{
    PENDING,
    IN_PROGRESS,
    DONE
};

enum class TaskPriority
{
    LOW,
    MEDIUM,
    HIGH
};

class Date
{
private:
    int day;
    int month;
    int year;

    bool isLeapYear(int year)
    {
        return (year % 400 == 0) ||
               (year % 4 == 0 && year % 100 != 0);
    }

    bool isValidDate(int day, int month, int year)
    {

        if (month < 1 || month > 12)
            return false;

        // Number of days in each month
        int daysInMonth[] = {
            31, 28, 31, 30,
            31, 30, 31, 31,
            30, 31, 30, 31};

        // February in leap year
        if (month == 2 && isLeapYear(year))
            daysInMonth[1] = 29;

        // Invalid day
        if (day < 1 || day > daysInMonth[month - 1])
            return false;

        return true;
    }

public:
    // Default constructor -> stores today's date
    Date()
    {
        time_t now = time(nullptr);
        tm *localTime = localtime(&now);

        day = localTime->tm_mday;
        month = localTime->tm_mon + 1;
        year = localTime->tm_year + 1900;
    }

    // Constructor with given date
    Date(int d, int m, int y)
    {
        if (!isValidDate(d, m, y))
            throw invalid_argument("Invalid date");

        day = d;
        month = m;
        year = y;
    }

    // Change date
    void setDate(int d, int m, int y)
    {
        if (!isValidDate(d, m, y))
            throw invalid_argument("Invalid date");

        day = d;
        month = m;
        year = y;
    }

    string getDate()
    {
        stringstream ss;
        // setfill('0') means:
        //  If there aren't enough characters, fill the empty space with 0

        ss << setfill('0')
           << setw(2) << day << "-"
           << setw(2) << month << "-"
           << setw(4) << year;

        return ss.str();
    }
    // Compare dates
    bool operator<(const Date &other) const
    {

        if (year != other.year)
            return year < other.year;

        if (month != other.month)
            return month < other.month;

        return day < other.day;
    }

    bool operator==(const Date &other) const
    {
        return day == other.day &&
               month == other.month &&
               year == other.year;
    }

    bool operator>(const Date &other) const
    {
        return other < *this;
    }
};

class Task;

class User
{
private:
    int m_id;
    string m_name;
    string m_email;
    unordered_set<Task *> m_createdTasks;
    unordered_set<Task *> m_assignedTasks;

public:
    User(const string &name, const string &email) : m_name(name), m_email(email)
    {
    }

    void addCreatedTask(Task *task)
    {
        if (!task)
            throw invalid_argument("Invalid Task");
        m_createdTasks.insert(task);
    }
    void addAssignedTask(Task *task)
    {
        if (!task)
            throw invalid_argument("Invalid Task");
        m_assignedTasks.insert(task);
    }
    void removeCreatedTask(Task *task)
    {
        if (!task)
            throw invalid_argument("Invalid Task");

        if (m_createdTasks.find(task) == m_createdTasks.end())
            throw logic_error("Task not found");

        m_createdTasks.erase(task);
    }
    void removeAssignedTask(Task *task)
    {
        if (!task)
            throw invalid_argument("Invalid Task");

        if (m_assignedTasks.find(task) == m_assignedTasks.end())
            throw logic_error("Task not found");

        m_assignedTasks.erase(task);
    }

    const string &getUserName() const { return m_name; }
    const string &getUserEmail() const { return m_email; }
    const unordered_set<Task *> &getCreatedTasks() const { return m_createdTasks; }
    const unordered_set<Task *> &getAssignedTasks() const { return m_assignedTasks; }
};

class Task
{
private:
    static int m_idCounter;
    int m_id;
    string m_title;
    string m_description;
    Date m_createdAt;
    Date m_completedAt;
    Date m_dueDate;
    bool m_isOverDue;
    TaskStatus m_taskStatus;
    TaskPriority m_priority;
    User *m_owner;
    User *m_assignee;

public:
    Task(const string &title, const string &desc, const Date &dueDate, TaskPriority priority, User *owner, User *assignee)
        : m_title(title), m_description(desc), m_createdAt(move(Date())), m_dueDate(move(dueDate)), m_priority(priority), m_owner(owner), m_assignee(assignee), m_isOverDue(false), m_taskStatus(TaskStatus::PENDING)
    {
        m_idCounter++;
        m_id = m_idCounter;
        m_assignee->addAssignedTask(this);
        m_owner->addCreatedTask(this);
    }

    void changeStatus(TaskStatus status)
    {
        if (m_taskStatus == TaskStatus::DONE)
        {
            throw logic_error("Task is already done");
        }

        if (status == TaskStatus::DONE)
        {
            Date today;
            if (today > m_dueDate)
            {
                m_isOverDue = true;
            }

            m_completedAt = move(today);
        }

        m_taskStatus = status;
    }

    void changeTitle(const string &title)
    {
        m_title = title;
    }
    void changeDescription(const string &desc)
    {
        m_description = desc;
    }

    void assignTo(User *user)
    {
        if (user == m_assignee)
            return;

        m_assignee->removeAssignedTask(this);
        user->addAssignedTask(this);
        m_assignee = user;
    }

    int getTaskId() const { return m_id; }
    User *getAssigee() const { return m_assignee; }
    User *getOwner() const { return m_owner; }
    const string &getTitle() const { return m_title; }
    const string &getDescription() const { return m_description; }
    TaskStatus getTaskStatus() const { return m_taskStatus; }
    void printTaks()
    {
        string priority;
        if (m_priority == TaskPriority::LOW)
            priority = "LOW";
        else if (m_priority == TaskPriority::MEDIUM)
            priority = "MEDIUM";
        else
            priority = "HIGH";

        string status;
        if (m_taskStatus == TaskStatus::PENDING)
            status = "PENDING";
        else if (m_taskStatus == TaskStatus::IN_PROGRESS)
            status = "IN_PROGRESS";
        else
            status = "DONE";

        cout << "------------------------------\n";
        cout << m_title << endl;
        cout << "------------------------------\n";
        cout << m_description << endl;
        cout << "Created At:    " << m_createdAt.getDate() << endl;
        cout << "Due date:  " << m_dueDate.getDate() << endl;
        cout << "Priority:  " << priority << endl;
        cout << "Status: " << status << endl;
        cout << "Owner: " << m_owner->getUserName() << endl;
        cout << "Assignee:  " << m_assignee->getUserName() << endl;
    }
};

int Task::m_idCounter = 0;

// Singleton class
class TaskManager
{
private:
    unordered_map<int, Task *> m_mapIdToTask;
    TaskManager()
    {
    }

    bool isTaskExist(int taskId)
    {
        if (m_mapIdToTask.find(taskId) == m_mapIdToTask.end() || m_mapIdToTask[taskId] == nullptr)
            return false;

        return true;
    }

    bool isUpdateAllowed(Task *task, User *user)
    {
        return task->getAssigee() == user;
    }

public:
    TaskManager(const TaskManager &) = delete;
    TaskManager &operator=(const TaskManager &) = delete;
    static TaskManager &getInstance()
    {
        static TaskManager obj;
        return obj;
    }

    int createTaks(const string &title, const string &desc, const Date &dueDate, TaskPriority priority, User *owner, User *assignee = nullptr)
    {
        if (!owner)
            throw invalid_argument("Task owner is required");

        if (title.length() == 0)
            throw invalid_argument("Task title can't be empty");

        if (dueDate < Date())
            throw invalid_argument("Due date can't be in past");

        if (!assignee)
            assignee = owner;

        Task *task = new Task(title, desc, dueDate, priority, owner, assignee);
        int tid = task->getTaskId();
        m_mapIdToTask[tid] = task;

        return tid;
    }

    void viewTask(int taskId)
    {
        if (!isTaskExist(taskId))
            throw invalid_argument("Invalid Task");

        m_mapIdToTask[taskId]->printTaks();
    }

    void updateTaskStatus(int taskId, User *user, TaskStatus status)
    {
        if (!isTaskExist(taskId))
            throw invalid_argument("Invalid Task");

        Task *task = m_mapIdToTask[taskId];

        if (!isUpdateAllowed(task, user))
            throw logic_error("Task update is not allowed to you");

        task->changeStatus(status);
    }

    void updateTaskTitle(int taskId, User *user, const string &title)
    {
        if (!isTaskExist(taskId))
            throw invalid_argument("Invalid Task");

        Task *task = m_mapIdToTask[taskId];

        if (!isUpdateAllowed(task, user))
            throw logic_error("Task update is not allowed to you");

        task->changeTitle(title);
    }

    void updateTaskDescription(int taskId, User *user, const string &desc)
    {
        if (!isTaskExist(taskId))
            throw invalid_argument("Invalid Task");

        Task *task = m_mapIdToTask[taskId];

        if (!isUpdateAllowed(task, user))
            throw logic_error("Task update is not allowed to you");

        task->changeDescription(desc);
    }

    void updateTaskAssignee(int taskId, User *user)
    {
        if (!user)
            throw invalid_argument("Invalid User");
        if (!isTaskExist(taskId))
            throw invalid_argument("Invalid Task");

        m_mapIdToTask[taskId]->assignTo(user);
    }

    void deleteTask(int taskId, User *user)
    {
        if (!isTaskExist(taskId))
            throw invalid_argument("Invalid Task");

        if (!(m_mapIdToTask[taskId]->getOwner() == user))
        {
            throw logic_error("Only owner can delete task");
        }

        user->removeCreatedTask(m_mapIdToTask[taskId]);
        m_mapIdToTask[taskId]->getAssigee()->removeAssignedTask(m_mapIdToTask[taskId]);

        delete m_mapIdToTask[taskId];
        m_mapIdToTask.erase(taskId);
    }

    vector<int> serachTasks(const string &text)
    {
        vector<int> ids;
        for (auto &it : m_mapIdToTask)
        {
            Task *task = m_mapIdToTask[it.first];
            string title = task->getTitle();
            string desc = task->getDescription();
            string inp = text;

            transform(inp.begin(), inp.end(), inp.begin(), [](char ch)
                      { return tolower(ch); });

            transform(title.begin(), title.end(), title.begin(), [](char ch)
                      { return tolower(ch); });

            transform(desc.begin(), desc.end(), desc.begin(), [](char ch)
                      { return tolower(ch); });

            if (title.find(inp) != string::npos || desc.find(inp) != string::npos)
            {
                ids.push_back(task->getTaskId());
            }
        }
        return ids;
    }

    vector<int> serchTaskByStatus(TaskStatus status)
    {
        vector<int> ids;
        for (auto &it : m_mapIdToTask)
        {
            Task *task = m_mapIdToTask[it.first];
            if (task->getTaskStatus() == status)
            {
                ids.push_back(task->getTaskId());
            }
        }

        return ids;
    }

    vector<int> getAllTasksId()
    {
        vector<int> ids;
        for (auto &it : m_mapIdToTask)
        {
            ids.push_back(it.first);
        }

        return ids;
    }

    ~TaskManager()
    {
        for (auto &it : m_mapIdToTask)
        {
            delete it.second;
        }
    }
};

int main()
{
    User u1("alice", "alice@gmail.com");
    User u2("bob", "bob@gmail.com");

    TaskManager &tm = TaskManager::getInstance();
    int t1 = tm.createTaks(
        "Learn Modern C++",
        "Learn new C++ industry standard practices with examples",
        Date(25, 8, 2026), TaskPriority::HIGH, &u1);
    int t2 = tm.createTaks(
        "Build a REST API",
        "Create a small API using modern C++",
        Date(26, 8, 2026), TaskPriority::MEDIUM, &u1, &u2);
    int t3 = tm.createTaks(
        "Review design patterns",
        "Review the examples in the design patterns folder",
        Date(27, 8, 2026), TaskPriority::LOW, &u2);

    if (t1 == t2 || t1 == t3 || t2 == t3 || tm.getAllTasksId().size() != 3 ||
        u1.getCreatedTasks().size() != 2 ||
        u2.getCreatedTasks().size() != 1 || u1.getAssignedTasks().size() != 1 ||
        u2.getAssignedTasks().size() != 2)
    {
        throw logic_error("Task creation consistency check failed");
    }

    tm.updateTaskStatus(t1, &u1, TaskStatus::IN_PROGRESS);
    tm.updateTaskAssignee(t1, &u2);
    tm.updateTaskTitle(t1, &u2, "Learn Advanced C++");
    tm.updateTaskDescription(t1, &u2, "Study advanced C++ features with examples");
    tm.updateTaskStatus(t2, &u2, TaskStatus::DONE);

    bool unauthorizedUpdateRejected = false;
    try
    {
        tm.updateTaskTitle(t1, &u1, "Unauthorized update");
    }
    catch (const logic_error &)
    {
        unauthorizedUpdateRejected = true;
    }
    if (!unauthorizedUpdateRejected)
    {
        throw logic_error("Unauthorized update was accepted");
    }
    cout << "Unauthorized update check: passed" << endl;

    // Finding the task based on given string input
    vector<int> foundTask = tm.serachTasks("Design Patterns");

    cout << "--------------------------------------" << endl;
    cout << "\nTasks found : " << foundTask.size() << endl;
    cout << "--------------------------------------" << endl;
    for (int id : foundTask)
    {
        tm.viewTask(id);
    }

    // Deleting the task
    tm.deleteTask(t1, &u1);

    if (tm.getAllTasksId().size() != 2 || u1.getCreatedTasks().size() != 1 ||
        u2.getAssignedTasks().size() != 2)
    {
        throw logic_error("Task deletion consistency check failed");
    }

    cout << "\n********** All Tasks **********" << endl;
    auto vt = tm.getAllTasksId();
    for (int id : vt)
    {
        tm.viewTask(id);
    }
    cout << "\nRemaining tasks count " << vt.size() << endl;
    return 0;
}
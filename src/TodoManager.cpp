#include "../include/TodoManager.hpp"
#include <algorithm>
#include <fstream>
#include <vector>

TodoManager::TodoManager() {
  loadFromFile();
  if (categories.empty()) {
    categories = {"General", "Work", "Personal", "School"};
    addTask("Learn C++ FTXUI",
            "- Master the component structure.\n- Figure out layout mechanics.",
            "Work");
    addTask("Read a Book", "Read at least 20 pages every day.", "Personal");
    saveToFile();
  }
}

const std::vector<std::unique_ptr<TodoItem>> &
TodoManager::getPendingTasks() const {
  return pending_tasks;
}

const std::vector<std::unique_ptr<TodoItem>> &
TodoManager::getCompletedTasks() const {
  return completed_tasks;
}

const std::vector<std::string> &TodoManager::getCategories() const {
  return categories;
}

void TodoManager::addTask(const std::string &title, const std::string &desc,
                          const std::string &category) {
  pending_tasks.push_back(
      std::make_unique<TodoItem>(TodoItem{title, desc, category}));
  saveToFile();
}

void TodoManager::addCategory(const std::string &category_name) {
  if (!category_name.empty() && std::find(categories.begin(), categories.end(),
                                          category_name) == categories.end()) {
    categories.push_back(category_name);
    saveToFile();
  }
}

void TodoManager::deletePendingTask(size_t index) {
  if (index < pending_tasks.size()) {
    pending_tasks.erase(pending_tasks.begin() + index);
    saveToFile();
  }
}

void TodoManager::completeTask(size_t index) {
  if (index < pending_tasks.size()) {        
    std::unique_ptr<TodoItem> task_to_move = std::move(pending_tasks[index]);
    pending_tasks.erase(pending_tasks.begin() + index);
    completed_tasks.push_back(std::move(task_to_move));
    saveToFile();
  }
}

void TodoManager::deleteCompletedTask(size_t index) {
  if (index < completed_tasks.size()) {
    completed_tasks.erase(completed_tasks.begin() + index);
    saveToFile();
  }
}

void TodoManager::saveToFile(const std::string &filename) {
  std::ofstream out(filename);
  if (!out.is_open())
    return;

  out << "[CATEGORIES]\n";
  for (const auto &cat : categories) {
    out << cat << "\n";
  }

  out << "[PENDING]\n";
  for (const auto &t : pending_tasks) {
    out << "TASK_START\n";
    out << t->category << "\n";
    out << t->title << "\n";
    out << t->description << "\n";
    out << "TASK_END\n"; 
  }

  out << "[COMPLETED]\n";
  for (const auto &t : completed_tasks) {
    out << "TASK_START\n";
    out << t->category << "\n";
    out << t->title << "\n";
    out << t->description << "\n";
    out << "TASK_END\n"; 
  }
}

void TodoManager::loadFromFile(const std::string &filename) {
  std::ifstream in(filename);
  if (!in.is_open())
    return;

  categories.clear();
  pending_tasks.clear();
  completed_tasks.clear();

  std::string line;
  std::string current_section = "";

  while (std::getline(in, line)) {
    if (line == "[CATEGORIES]" || line == "[PENDING]" || line == "[COMPLETED]") {
      current_section = line;
      continue;
    }

    if (current_section == "[CATEGORIES]") {
      if (!line.empty())
        categories.push_back(line);
    } 
    else if (current_section == "[PENDING]" || current_section == "[COMPLETED]") {
      if (line == "TASK_START") {
        std::string cat, title, desc = "";
        std::getline(in, cat);
        std::getline(in, title);

        std::string desc_line;
        bool first_line = true;
        while (std::getline(in, desc_line) && desc_line != "TASK_END") {
          if (!first_line)
            desc += "\n";
          desc += desc_line;
          first_line = false;
        }

        if (current_section == "[PENDING]") {
          pending_tasks.push_back(std::make_unique<TodoItem>(TodoItem{title, desc, cat}));
        } else {
          completed_tasks.push_back(std::make_unique<TodoItem>(TodoItem{title, desc, cat}));
        }
      }
    }
  }
}
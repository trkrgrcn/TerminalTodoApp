#include <algorithm>
#include <ftxui/component/app.hpp>
#include <ftxui/component/component_options.hpp>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <sstream>

#include "ftxui/component/component.hpp"
#include "ftxui/component/event.hpp"
#include "ftxui/component/screen_interactive.hpp"
#include "ftxui/dom/elements.hpp"

#include "TodoManager.hpp"

using namespace ftxui;

// 📝 Özel Markdown İşleyicimiz
Element RenderCustomMarkdown(const std::string& raw_text) {
    if (raw_text.empty()) {
        return text("No description available") | color(Color::GrayDark);
    }

    Elements lines;
    std::stringstream ss(raw_text);
    std::string line;
    bool is_code_block = false;

    while (std::getline(ss, line)) {
        if (line.size() >= 3 && line.substr(0, 3) == "```") {
            is_code_block = !is_code_block; 
            continue; 
        }
        if (is_code_block) {
            lines.push_back(text("  " + line) | color(Color::MagentaLight) | dim);
            continue;
        }
        if (!line.empty() && line[0] == '#') {
            size_t hash_count = 0;
            while (hash_count < line.size() && line[hash_count] == '#') hash_count++;
            std::string content = line.substr(hash_count);
            if (!content.empty() && content[0] == ' ') content = content.substr(1);
            if (hash_count == 1) {
                lines.push_back(text("• " + content) | bold | color(Color::RedLight) | underlined);
            } else {
                lines.push_back(text(content) | bold | color(Color::YellowLight));
            }
            continue;
        }
        if (line.size() >= 2 && line[0] == '-' && line[1] == ' ') {
            lines.push_back(hbox({ text("  • ") | color(Color::CyanLight), paragraph(line.substr(2)) }));
            continue;
        }
        if (line.find("**") != std::string::npos) {
            Elements inline_elements;
            size_t pos = 0;
            bool is_bold = false;
            while (pos < line.size()) {
                size_t next_stars = line.find("**", pos);
                if (next_stars == std::string::npos) {
                    inline_elements.push_back(text(line.substr(pos)));
                    break;
                }
                if (next_stars > pos) {
                    std::string part = line.substr(pos, next_stars - pos);
                    inline_elements.push_back(is_bold ? text(part) | bold | color(Color::White) : text(part));
                }
                is_bold = !is_bold;
                pos = next_stars + 2;
            }
            lines.push_back(hbox(inline_elements));
            continue;
        }
        lines.push_back(paragraph(line));
    }
    return vbox(lines);
}

int main() {
  auto screen = ScreenInteractive::Fullscreen();
  TodoManager manager;

  std::vector<std::string> pending_titles;
  std::vector<std::string> ui_categories;
  std::vector<std::string> completed_titles;

  int selected_pending_idx = 0;
  int selected_category_idx = 0;
  int selected_completed_idx = 0;
  int active_tab_idx = 0;
  int active_list_focus = 0;

  std::string task_title_input = "";
  std::string task_desc_input = "";
  std::string new_category_input = ""; 

  auto refresh_ui_lists = [&]() {
    pending_titles.clear();
    ui_categories.clear();
    completed_titles.clear();
    for (const auto &task : manager.getPendingTasks()) pending_titles.push_back(task->title);
    for (const auto &cat : manager.getCategories()) ui_categories.push_back(cat);
    for (const auto &task : manager.getCompletedTasks()) completed_titles.push_back(task->title);
  };
  refresh_ui_lists();

  auto comp_menu_pending = Menu(&pending_titles, &selected_pending_idx);
  auto comp_menu_completed = Menu(&completed_titles, &selected_completed_idx);
  auto drop_category = Dropdown(&ui_categories, &selected_category_idx);

  Component input_title = Input(&task_title_input, "Enter Title ...");
  InputOption desc_options; desc_options.multiline = true; 
  Component input_desc = Input(&task_desc_input, "Enter Description ...", desc_options);
  Component input_new_cat = Input(&new_category_input, "New Category Name ...");

  auto btn_show_dialog = Button("➕ ADD NEW TASK", [&] {
        task_title_input = ""; task_desc_input = ""; new_category_input = "";
        selected_category_idx = 0; active_tab_idx = 1;
  }, ButtonOption::Animated());

  auto btn_dialog_save = Button("💾 SAVE TASK", [&] {
        if (!task_title_input.empty()) {
          manager.addTask(task_title_input, task_desc_input, ui_categories[selected_category_idx]);
          refresh_ui_lists(); active_tab_idx = 0;
        }
  }, ButtonOption::Animated());

  auto btn_dialog_cancel = Button("❌ CANCEL", [&] { active_tab_idx = 0; }, ButtonOption::Animated());
  auto btn_add_category = Button("➕ ADD CATEGORY", [&] {
        if (!new_category_input.empty()) { manager.addCategory(new_category_input); refresh_ui_lists(); new_category_input = ""; }
  }, ButtonOption::Animated());

  auto main_container = Container::Vertical({comp_menu_pending, comp_menu_completed, btn_show_dialog});
  auto cat_management_container = Container::Horizontal({input_new_cat, btn_add_category});
  auto dialog_buttons_container = Container::Horizontal({btn_dialog_save, btn_dialog_cancel});
  auto dialog_container = Container::Vertical({input_title, drop_category, cat_management_container, input_desc, dialog_buttons_container});

  auto global_container = Container::Tab({main_container, dialog_container}, &active_tab_idx);

  auto event_handler = CatchEvent(global_container, [&](Event event) {
    if (active_tab_idx == 1 && event == Event::Escape) { active_tab_idx = 0; return true; }
    if (active_tab_idx == 0 && event == Event::Character('q')) { screen.ExitLoopClosure()(); return true; }
    if (active_tab_idx == 0 && comp_menu_pending->Focused()) active_list_focus = 0;
    else if (active_tab_idx == 0 && comp_menu_completed->Focused()) active_list_focus = 1;

    if (active_tab_idx == 0 && event == Event::Character('d')) {
        if (active_list_focus == 0 && !pending_titles.empty()) { manager.deletePendingTask(selected_pending_idx); refresh_ui_lists(); return true; }
        else if (active_list_focus == 1 && !completed_titles.empty()) { manager.deleteCompletedTask(selected_completed_idx); refresh_ui_lists(); return true; }
    }
    if (active_tab_idx == 0 && active_list_focus == 0 && !pending_titles.empty() && event == Event::Character(' ')) {
        manager.completeTask(selected_pending_idx); refresh_ui_lists(); return true;
    }
    return false;
  });

  auto layout_renderer = Renderer(event_handler, [&]() -> Element {
    auto left_panel = vbox({
        vbox({text("⏳ PENDING TASKS") | bold | color(Color::YellowLight), separator(), comp_menu_pending->Render() | vscroll_indicator | frame}) | border | flex,
        vbox({text("✅ COMPLETED TASKS") | bold | color(Color::GreenLight), separator(), comp_menu_completed->Render() | vscroll_indicator | frame}) | border | flex
    }) | size(WIDTH, EQUAL, 45);

    auto right_panel = vbox({
        text("📋 TASK DETAILS") | bold | color(Color::CyanLight), separator(),
        text((active_list_focus == 0 && !pending_titles.empty()) ? "📌 Title: " + manager.getPendingTasks()[selected_pending_idx]->title : (active_list_focus == 1 && !completed_titles.empty()) ? "📌 Title: " + manager.getCompletedTasks()[selected_completed_idx]->title : "No task selected") | bold,
        text((active_list_focus == 0 && !pending_titles.empty()) ? "🏷️ Category: [" + manager.getPendingTasks()[selected_pending_idx]->category + "]" : (active_list_focus == 1 && !completed_titles.empty()) ? "🏷️ Category: [" + manager.getCompletedTasks()[selected_completed_idx]->category + "]" : "") | color(Color::Cyan),
        separator(),
        text("📝 Description:") | bold | color(Color::GrayLight), separator(),
        vbox({ (active_list_focus == 0 && !pending_titles.empty()) ? RenderCustomMarkdown(manager.getPendingTasks()[selected_pending_idx]->description) : (active_list_focus == 1 && !completed_titles.empty()) ? RenderCustomMarkdown(manager.getCompletedTasks()[selected_completed_idx]->description) : text("No description available") }) | vscroll_indicator | frame | flex
    }) | border | flex;

    auto main_view = vbox({
        text("--- TERMINAL TASK MANAGER ---") | hcenter | bold | color(Color::Green),
        separator(),
        hbox({left_panel, text(" "), right_panel}) | flex,
        separator(), 
        btn_show_dialog->Render() | hcenter
    }) | border | flex;

    if (active_tab_idx == 1) {
      // 🛠️ ÇÖZÜM: Önce boyutu sabitliyoruz (size), sonra ortalıyoruz (center)
      auto dialog_view = vbox({
          text("🆕 CREATE NEW TASK") | bold | hcenter | color(Color::Green),
          separator(),
          vbox({
              text(" 📋 Task Title") | bold, input_title->Render() | border,
              text(" 📂 Select Category") | bold, vbox({ drop_category->Render() | border }) | size(HEIGHT, GREATER_THAN, 5),
              text(" ✨ Quick Add New Category") | bold, hbox({input_new_cat->Render() | border | flex, text(" "), btn_add_category->Render() | center}),
              text(" 📝 Description") | bold, input_desc->Render() | border | vscroll_indicator | frame | size(HEIGHT, EQUAL, 6),
          }) | flex,
          separator(),
          hbox({btn_dialog_save->Render() | flex, text("   "), btn_dialog_cancel->Render() | flex})
      }) 
      | size(WIDTH, EQUAL, 74) 
      | size(HEIGHT, EQUAL, 30) 
      | border 
      | bgcolor(Color::Black) 
      | center;

      return dbox(main_view, dialog_view);
    }
    return main_view;
  });

  screen.Loop(layout_renderer);
  return 0;
}
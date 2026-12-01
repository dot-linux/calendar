// SPDX-FileCopyrightText: 2026 Reion Wong <reionwong@gmail.com>
// SPDX-License-Identifier: BSD-3-Clause

#pragma once

#include <base/signal.h>
#include <ui/view.h>

#include <functional>
#include <string>
#include <vector>

namespace dot::ui {
class HeaderButton;
class HeaderButtonGroup;
class Icon;
class Label;
class SearchField;
class SegmentedControl;
}

class CalendarWindow;

// A pill on the calendar's surface: a round one for an icon, a wider one for text.
class NavigationButton : public dot::ui::View
{
public:
    // An icon name, or the text with an empty one.
    NavigationButton(std::string icon, std::string text = {});

    dot::ui::SizeF sizeHint() const override;
    bool acceptsPointer() const override { return true; }

    std::function<void()> onClicked;

protected:
    void layout() override;
    void paint(dot::ui::Painter& painter) override;
    void pointerEnter() override;
    void pointerLeave() override;
    void pointerPress(const dot::ui::PointerEvent& event) override;
    void pointerRelease(const dot::ui::PointerEvent& event) override;

private:
    dot::ui::Icon* m_icon = nullptr;
    dot::ui::Label* m_label = nullptr;
    bool m_hovered = false;
    bool m_pressed = false;
};

// The title bar's tools: the sidebar button at the start, the view switch in
// the middle, search at the end.
class HeaderBar : public dot::ui::View
{
public:
    explicit HeaderBar(CalendarWindow* window);
    ~HeaderBar() override;

    // Where the window buttons go from the top: on the title's capitals.
    double buttonsTopMargin() const;
    dot::ui::SearchField* searchField() const { return m_search; }
    dot::ui::HeaderButton* sidebarButton() const { return m_sidebarButton; }

    std::function<void(const std::string& text)> onSearchChanged;

protected:
    void layout() override;

private:
    CalendarWindow* m_window;
    dot::ui::Label* m_title;
    dot::ui::HeaderButtonGroup* m_sidebarGroup;
    dot::ui::HeaderButton* m_sidebarButton;
    dot::ui::SegmentedControl* m_viewSwitch;
    dot::ui::SearchField* m_search;
    std::vector<dot::base::Subscription> m_subscriptions;
};

// The period's title with the previous, today and next buttons.
class NavigationRow : public dot::ui::View
{
public:
    explicit NavigationRow(CalendarWindow* window);
    ~NavigationRow() override;

    // The title can reach below the buttons.
    double rowHeight() const;

protected:
    void layout() override;

private:
    double titleTop() const;

    CalendarWindow* m_window;
    dot::ui::Label* m_title;
    NavigationButton* m_previous;
    NavigationButton* m_today;
    NavigationButton* m_next;
    std::vector<dot::base::Subscription> m_subscriptions;
};

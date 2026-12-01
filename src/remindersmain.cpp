// SPDX-FileCopyrightText: 2026 Reion Wong <reionwong@gmail.com>
// SPDX-License-Identifier: BSD-3-Clause

#include "calendarstore.h"
#include "reminderservice.h"

#include <base/dbus.h>
#include <base/event_loop.h>
#include <base/i18n.h>
#include <base/locale.h>
#include <base/session_language.h>


int main()
{
    dot::base::Locale::setProcessLocale();
    dot::i18n::setDomain("dot-calendar");
    dot::base::EventLoop loop;
    dot::base::dbus::Connection* bus = dot::base::dbus::Connection::session(&loop);
    if (!bus || !bus->requestName("org.dot.CalendarReminders"))
        return 0;

    dot::base::SessionLanguage language(bus);
    CalendarStore store;
    ReminderService service(&store, bus);

    // A wake from suspend checks at once rather than when the timer, which
    // stood still meanwhile, runs out.
    dot::base::dbus::Match sleep;
    if (dot::base::dbus::Connection* system = dot::base::dbus::Connection::system(&loop)) {
        dot::base::dbus::Proxy login(system, "org.freedesktop.login1", "/org/freedesktop/login1",
                                          "org.freedesktop.login1.Manager");
        sleep = login.onSignal("PrepareForSleep", [&service](const dot::base::dbus::Message& message) {
            bool sleeping = true;
            if (message.read(sleeping) && !sleeping)
                service.check();
        });
    }
    store.loadAsync();
    return loop.run();
}

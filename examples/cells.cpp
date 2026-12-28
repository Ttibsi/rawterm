#include <rawterm/color.h>
#include <rawterm/core.h>
#include <rawterm/cursor.h>

#include <chrono>
#include <iostream>
#include <string>

using namespace std::string_literals;

using namespace std::chrono;

int main() {
    rawterm::enable_raw_mode();
    rawterm::enter_alt_screen();
    rawterm::Cursor c = rawterm::Cursor();
    c.reset();

    rawterm::Pos term_size = rawterm::get_term_size();
    bool toggle = false;
    const time_point<high_resolution_clock> start = high_resolution_clock::now();

    for (int i = 1; i <= term_size.horizontal; i++) {
        for (int j = 1; j <= term_size.vertical; j++) {
            if (toggle) {
                std::cout << rawterm::set_background(" "s, rawterm::Colors::black);
                toggle = false;
            } else {
                std::cout << rawterm::set_background(" "s, rawterm::Colors::white);
                toggle = true;
            }
        }
    }

    const time_point<high_resolution_clock> end = high_resolution_clock::now();
    const int cell_count = term_size.horizontal * term_size.vertical;
    const milliseconds ms = duration_cast<milliseconds>(end - start);

    auto k = rawterm::wait_for_input();
    rawterm::exit_alt_screen();

    std::cout << "Printed " << cell_count << " cells in " << ms.count() << "ms\n";
    return 0;
}

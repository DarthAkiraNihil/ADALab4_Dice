#include <format>
#include <fstream>
#include <iostream>
#include <map>
#include <random>
#include <x86gprintrin.h>
#include "dice.h"

namespace {

    using u64 = std::uint64_t;

    std::mt19937 rng{std::random_device{}()};
    constexpr u32 ROLLS = 1024 * 1024 * 1024;
    constexpr u32 MILESTONE_CHECK = 1024 * 1024 * 128;

    void run_research(const std::vector<Dices>& research, const std::string& prefix) {

        std::ofstream all_dice_data(std::format("{}_all_dices.csv", prefix));

        if (!all_dice_data.is_open()) {
            std::cout << "Could not open research report file. Session terminated" << std::endl;
            return;
        }

        all_dice_data << "dices,value,rollings_count" << std::endl;

        for (const Dices& dices: research) {
            std::map<i32, u32> freq{};
            std::string dice_sequence = dices_to_string(dices, true);
            std::ofstream dice_data(std::format("{}_{}.csv", prefix, dice_sequence));

            if (!dice_data.is_open()) {
                std::cout << "Could not open research report file. Session terminated" << std::endl;
                return;
            }

            const u64 start = __rdtsc();
            std::cout << "Researching value distribution of " << dices_to_string(dices) << std::endl
                      << "Started at: " << start << std::endl; // NOLINT

            for (int _ = 0; _ < ROLLS; _++) {
                int val = roll_dice(rng, dices);
                if (!freq.contains(val)) {
                    freq[val] = 0;
                }

                freq[val]++;

                [[unlikely]]
                if (_ % MILESTONE_CHECK == 0 && _ != 0) {
                    std::cout << "Milestone has passed. Roll = " << _ << ", Time = " << __rdtsc() - start << std::endl;
                }
            }

            std::cout << "Dumping research data..." << std::endl;

            dice_data << "value,rollings_count" << std::endl;

            const int min_v = min_value_of_dices(dices);
            const int max_v = max_value_of_dices(dices);

            for (int v = min_v; v <= max_v; v++) {
                if (freq.contains(v)) {
                    dice_data << v << "," << freq[v] << std::endl;
                    all_dice_data << dice_sequence << "," << v << "," << freq[v] << std::endl;
                } else {
                    dice_data << v << "," << 0 << std::endl;
                    all_dice_data << dice_sequence << "," << v << "," << 0 << std::endl;
                }
            }

            dice_data.close();
        }

        all_dice_data.close();
    }
} // namespace

int main() {

    Result<Dices> d = string_to_dices("2d4+1,5d6,d10,d3");

    const std::vector<Dices> main_research = {
        {Dice::d6()},
        {Dice::d6(2)},
        {Dice::d6(3)},
        {Dice::d10()},
        {Dice::d10(2)},
        {Dice::d10(3)},
    };

    const std::vector<Dices> additional_research = {
        {Dice::d4()},
        {Dice::d4(2)},
        {Dice::d4(3)},
        {Dice::d8()},
        {Dice::d8(2)},
        {Dice::d8(3)},
        {Dice::d12()},
        {Dice::d12(2)},
        {Dice::d12(3)},
        {Dice::d20()},
        {Dice::d20(2)},
        {Dice::d20(3)},
        {{.count = 1, .sides = 11, .mod = -1}}};

    const std::vector<Dices> funny_research = {
        {{.count = 2, .sides = 6, .mod = 2}, {.count = 3, .sides = 10}},
        {
            {.count = 1, .sides = 2, .mod = 3},
            {.count = 4, .sides = 5, .mod = 6},
        },
        {
            {.count = 1, .sides = 2, .mod = 3},
            {.count = 4, .sides = 5, .mod = 6},
            {.count = 7, .sides = 8, .mod = 9},
            {.count = 10, .sides = 11, .mod = 12},
        },
        {{.count = 69, .sides = 420, .mod = 80085}}};

    run_research(main_research, "main");
    run_research(additional_research, "additional");
    run_research(funny_research, "funny");

    return 0;
}

//
// Created by EgrZver on 17.11.2026.
//

#ifndef ADALAB4_DICE_DICE_H
#define ADALAB4_DICE_DICE_H

#include <bits/stdc++.h>
#include <random>
#include <vector>

using i32 = std::int32_t;
using u32 = std::uint32_t;
using size = std::size_t;

template<typename T>
struct Result {
        T value;
        bool ok;

        static Result not_ok() {
            return {.ok = false};
        }
};

struct Dice {
        u32 count = 0;
        u32 sides = 0;
        i32 mod = 0;

        static Dice d4(const u32 count = 1) {
            return {.count = count, .sides = 4, .mod = 0};
        }

        static Dice d6(const u32 count = 1) {
            return {.count = count, .sides = 6, .mod = 0};
        }

        static Dice d8(const u32 count = 1) {
            return {.count = count, .sides = 8, .mod = 0};
        }

        static Dice d10(const u32 count = 1) {
            return {.count = count, .sides = 10, .mod = 0};
        }

        static Dice d12(const u32 count = 1) {
            return {.count = count, .sides = 12, .mod = 0};
        }

        static Dice d20(const u32 count = 1) {
            return {.count = count, .sides = 20, .mod = 0};
        }

        int min_value() const {
            return count + mod;
        }

        int max_value() const {
            return count * sides + mod;
        }
};

using RandomEngine = std::mt19937;
using Dices = std::vector<Dice>;

inline int roll_dice(RandomEngine& engine, const Dices& dices) {

    int result = 0;
    for (const Dice& dice: dices) {
        std::uniform_int_distribution<> dist(1, dice.sides);
        for (int _ = 0; _ < dice.count; _++) {
            result += dist(engine);
        }

        result += dice.mod;
    }

    return result;
}

inline int min_value_of_dices(const Dices& dices) {
    int result = 0;
    for (const Dice& dice: dices) {
        result += dice.min_value();
    }
    return result;
}

inline int max_value_of_dices(const Dices& dices) {
    int result = 0;
    for (const Dice& dice: dices) {
        result += dice.max_value();
    }
    return result;
}

inline std::string dices_to_string(const Dices& dices, const bool sanitize = false) {
    std::stringstream ss;

    for (int i = 0; i < dices.size(); ++i) {
        const Dice d = dices[i];
        if (d.count <= 0) {
            continue;
        }

        if (d.count > 1) {
            ss << d.count;
        }

        ss << 'd' << d.sides;

        if (d.mod > 0) {
            ss << '+' << d.mod;
        } else if (d.mod < 0) {
            ss << '-' << -d.mod;
        }

        if (i < dices.size() - 1) {
            ss << (sanitize ? '_' : ',');
        }
    }

    return ss.str();
}

inline Result<Dice> string_to_dice(const std::string& dice) {
    static const std::regex pattern(R"(^(\d*)[dD](\d+)([+-]\d+)?$)");

    if (std::smatch matches; std::regex_match(dice, matches, pattern)) {
        Dice result;
        result.count = matches[1].str().empty() ? 1 : std::stoi(matches[1].str());
        result.sides = std::stoi(matches[2].str());
        result.mod = matches[3].str().empty() ? 0 : std::stoi(matches[3].str());
        return {.value = result, .ok = true};
    }

    return Result<Dice>::not_ok();
}

inline Result<Dices> string_to_dices(const std::string& str, const bool from_sanitized = false) {

    const size count_of_dices = std::ranges::count(str, from_sanitized ? '_' : ',') + 1;
    Dices dices{count_of_dices};

    const std::regex delim(from_sanitized ? "_" : ",");
    std::sregex_token_iterator it(str.begin(), str.end(), delim, -1);
    const std::sregex_token_iterator end;

    int i = 0;
    while (it != end) {
        const Result<Dice> dice = string_to_dice(*it);
        if (!dice.ok) {
            return Result<Dices>::not_ok();
        }

        dices[i] = dice.value;
        ++it;
        ++i;
    }

    return {.value = dices, .ok = true};
}

#endif // ADALAB4_DICE_DICE_H

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>

#define FMT_HEADER_ONLY
#include <fmt/format.h>
#include <nlohmann/json.hpp>
#include <cxxopts.hpp>

using nlohmann::json;

struct Item {
    std::string sku;
    std::string name;
    int quantity;
    double unit_price;
};

int main(int argc, char** argv) {
    cxxopts::Options options("invreport", "Inventory report generator");
    options.add_options()
        ("f,file", "Inventory JSON file", cxxopts::value<std::string>()->default_value("data/inventory.json"))
        ("m,min-value", "Only show items whose total value is at least this", cxxopts::value<double>()->default_value("0"))
        ("s,sort", "Sort by total value, descending")
        ("h,help", "Print usage");

    auto args = options.parse(argc, argv);
    if (args.count("help")) {
        fmt::print("{}\n", options.help());
        return 0;
    }

    const auto path = args["file"].as<std::string>();
    std::ifstream in(path);
    if (!in) {
        fmt::print(stderr, "error: cannot open {}\n", path);
        return 1;
    }

    json doc;
    try {
        in >> doc;
    } catch (const json::parse_error& e) {
        fmt::print(stderr, "error: invalid JSON in {}: {}\n", path, e.what());
        return 1;
    }

    std::vector<Item> items;
    for (const auto& j : doc.at("items")) {
        items.push_back({
            j.at("sku").get<std::string>(),
            j.at("name").get<std::string>(),
            j.at("quantity").get<int>(),
            j.at("unit_price").get<double>(),
        });
    }

    const double min_value = args["min-value"].as<double>();
    if (args.count("sort")) {
        std::sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
            return a.quantity * a.unit_price > b.quantity * b.unit_price;
        });
    }

    fmt::print("Inventory report: {}\n\n", doc.value("warehouse", "unknown warehouse"));
    fmt::print("{:<10} {:<24} {:>6} {:>12} {:>12}\n", "SKU", "NAME", "QTY", "UNIT PRICE", "TOTAL");
    fmt::print("{:-<68}\n", "");

    double grand_total = 0.0;
    int shown = 0;
    for (const auto& it : items) {
        const double total = it.quantity * it.unit_price;
        grand_total += total;
        if (total < min_value) continue;
        fmt::print("{:<10} {:<24} {:>6} {:>12.2f} {:>12.2f}\n",
                   it.sku, it.name, it.quantity, it.unit_price, total);
        ++shown;
    }

    fmt::print("{:-<68}\n", "");
    fmt::print("{} of {} items shown, grand total value: ${:.2f}\n",
               shown, items.size(), grand_total);
    return 0;
}

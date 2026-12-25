#include <array>
#include <thread>

#include "check.hpp"
#include "core/latest.hpp"

using namespace fpn;

namespace {

void onlyTheLastValueCounts() {
    Latest<int> latest;
    CHECK(!latest.hasNew());
    CHECK(!latest.refresh());

    for (int i = 1; i <= 5; ++i) {
        latest.back() = i;
        latest.publish();
    }
    CHECK(latest.hasNew());
    CHECK(latest.refresh());
    CHECK(latest.front() == 5);

    // It has already been seen
    CHECK(!latest.hasNew());
    CHECK(!latest.refresh());
    CHECK(latest.front() == 5);
}

void theReaderKeepsItsValueWhileOthersArrive() {
    Latest<int> latest;
    latest.back() = 1;
    latest.publish();
    CHECK(latest.refresh());

    latest.back() = 2;
    latest.publish();
    latest.back() = 3;
    latest.publish();
    CHECK(latest.front() == 1);
    CHECK(latest.refresh());
    CHECK(latest.front() == 3);
}

void closingWakesTheReader() {
    Latest<int> latest;
    std::thread reader([&] { CHECK(!latest.wait()); });
    latest.close();
    reader.join();

    // What was published before closing is still delivered
    Latest<int> other;
    other.back() = 7;
    other.publish();
    other.close();
    CHECK(other.wait());
    CHECK(other.front() == 7);
    CHECK(!other.wait());
}

// One thread writes as fast as it can and another one reads
void neverHalfWrittenNorOutOfOrder() {
    constexpr int kValues = 200000;
    Latest<std::array<int, 64>> latest;

    std::thread writer([&] {
        for (int i = 1; i <= kValues; ++i) {
            latest.back().fill(i);
            latest.publish();
        }
        latest.close();
    });

    int last = 0;
    while (latest.wait()) {
        const auto& value = latest.front();
        for (int element : value) CHECK(element == value[0]);
        CHECK(value[0] > last);
        last = value[0];
    }
    writer.join();
    CHECK(last == kValues);
}

}  // namespace

int main() {
    onlyTheLastValueCounts();
    theReaderKeepsItsValueWhileOthersArrive();
    closingWakesTheReader();
    neverHalfWrittenNorOutOfOrder();
}

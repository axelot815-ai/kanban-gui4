#include <gtest/gtest.h>
#include <string>
#include <vector>
#include "znachtabl.hpp"

znachTabl doska() {
    znachTabl d;
    d.adRazrab("Anton");
    d.adRazrab("Bob");
    d.adElement(1, "Login page", "Bob", Status::Assigned);
    d.adElement(2, "DB schema", "Bob", Status::Assigned);
    d.adElement(3, "REST API", "Bob", Status::Assigned);
    return d;
}

TEST(UnicalEl, idEstSpiske) {
    std::vector<Tablica> arr(1);
    arr[0].id = 1;
    EXPECT_TRUE(unicalEl(arr, 1));
}

TEST(UnicalEl, NOidEstSpiske) {
    std::vector<Tablica> arr(1);
    arr[0].id = 1;
    EXPECT_FALSE(unicalEl(arr, 50));
}

TEST(NuznElement, EstRazrab) {
    std::vector<std::string> s = {"Anton", "Bob"};
    EXPECT_TRUE(ectRazrab(s, "Bob"));
}

TEST(NuznElement, NOEstRazrab) {
    std::vector<std::string> s = {"Anton", "Bob"};
    EXPECT_FALSE(ectRazrab(s, "Andrey"));
}

TEST(NaityNomer, NaityNimerPoID) {
    std::vector<Tablica> arr(3);
    arr[0].id = 5;
    arr[1].id = 10;
    arr[2].id = 20;
    EXPECT_EQ(1, nuznElenment(arr, 10));
}

TEST(ProvercaClassa, DobavlenieElementov) {
    znachTabl d = doska();
    auto t = d.zadachi().size();
    d.adElement(10, "Elbruso", "Anton", Status::Backlog);
    ASSERT_EQ(d.zadachi().size(), t + 1);
    EXPECT_EQ(d.zadachi().back().id, 10);
    EXPECT_EQ(d.zadachi().back().nam, "Elbruso");
    EXPECT_EQ(d.zadachi().back().razrab, "Anton");
    EXPECT_EQ(d.zadachi().back().stat, Status::Backlog);
}

TEST(ProvercaClassa, OtricId) {
    znachTabl d = doska();
    auto t = d.zadachi().size();
    d.adElement(-10, "Elbruso", "Anton", Status::Backlog);
    EXPECT_EQ(d.zadachi().size(), t);
}

TEST(ProvercaClassa, UnicID) {
    znachTabl d = doska();
    auto t = d.zadachi().size();
    ASSERT_EQ(t, 4u);
    auto before = d.zadachi().at(1);
    ASSERT_EQ(before.id, 1);
    d.adElement(1, "Elbruso", "Anton", Status::Backlog);
    ASSERT_EQ(d.zadachi().size(), t);
    EXPECT_EQ(d.zadachi().at(1).id, before.id);
    EXPECT_EQ(d.zadachi().at(1).nam, before.nam);
    EXPECT_EQ(d.zadachi().at(1).razrab, before.razrab);
    EXPECT_EQ(d.zadachi().at(1).stat, before.stat);
}

TEST(ProvercaClassa, NoolId) {
    znachTabl d = doska();
    auto t = d.zadachi().size();
    ASSERT_EQ(t, 4u);
    auto before = d.zadachi().at(0);
    ASSERT_EQ(before.id, 0);
    d.adElement(0, "Elbruso", "Anton", Status::Backlog);
    ASSERT_EQ(d.zadachi().size(), t);
    EXPECT_EQ(d.zadachi().at(0).id, before.id);
    EXPECT_EQ(d.zadachi().at(0).nam, before.nam);
    EXPECT_EQ(d.zadachi().at(0).razrab, before.razrab);
    EXPECT_EQ(d.zadachi().at(0).stat, before.stat);
}

TEST(ProvercaClassa, NeprName) {
    znachTabl d = doska();
    auto t = d.zadachi().size();
    d.adElement(10, "Elbruso", "Alina", Status::Backlog);
    EXPECT_EQ(d.zadachi().size(), t);
}

TEST(ProvNaznZadach, NalichRazr) {
    znachTabl d = doska();
    d.adElement(10, "Elbruso", "Bob", Status::Backlog);
    ASSERT_EQ(d.zadachi().back().id, 10);
    ASSERT_EQ(d.zadachi().back().razrab, "Bob");
    ASSERT_EQ(d.zadachi().back().stat, Status::Backlog);
    d.naznZadach(10, "Anton");
    EXPECT_EQ(d.zadachi().back().razrab, "Anton");
    EXPECT_EQ(d.zadachi().back().stat, Status::Assigned);
}

TEST(ProvNaznZadach, NetRazrab) {
    znachTabl d = doska();
    d.adElement(10, "Elbruso", "Bob", Status::Backlog);
    ASSERT_EQ(d.zadachi().back().id, 10);
    ASSERT_EQ(d.zadachi().back().razrab, "Bob");
    ASSERT_EQ(d.zadachi().back().stat, Status::Backlog);
    d.naznZadach(10, "Nikita");
    EXPECT_EQ(d.zadachi().back().razrab, "Bob");
    EXPECT_EQ(d.zadachi().back().stat, Status::Backlog);
}

TEST(ProvNaznZadach, NeTotStat) {
    znachTabl d = doska();
    d.adRazrab("Alina");
    d.adElement(10, "Elbruso", "Alina", Status::Done);
    ASSERT_EQ(d.zadachi().back().id, 10);
    ASSERT_EQ(d.zadachi().back().stat, Status::Done);
    d.naznZadach(10, "Bob");
    EXPECT_EQ(d.zadachi().back().razrab, "Alina");
    EXPECT_EQ(d.zadachi().back().stat, Status::Done);
}

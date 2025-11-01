#include <TTree.h>
#include <TChain.h>
#include <TFile.h>
#include <DASClasses.hxx>

void write_data(const char *name, const char *treename, int first, int last)
{
    auto file = std::make_unique<TFile>(name, "RECREATE");
    auto tree = std::make_unique<TTree>(treename, treename);

    DAS::GenEvent evt{};
    tree->Branch("genEvents", &evt);

    int value{};
    tree->Branch("value", &value);

    std::vector<DAS::Weight> startingWeights{{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 5}};
    for (auto &weight : startingWeights)
    {
        weight.v += first;
        weight.i += first;
    }
    for (auto i = first; i < last; ++i)
    {
        for (auto &weight : startingWeights)
        {
            weight.v++;
            weight.i++;
        }

        evt.weights = startingWeights;

        value = i;

        tree->Fill();
    }

    file->Write();
}

constexpr static auto fileName{"test_file.root"};
constexpr static auto treeName{"treeName"};
constexpr static auto chainName{"chainName"};

constexpr static auto fileName_0_0{"stepzero_0.root"};
constexpr static auto fileName_0_1{"stepzero_1.root"};
constexpr static auto treeName_0{"stepzerotree"};
constexpr static auto chainName_0{"stepzerochain"};

constexpr static auto fileName_1{"stepone.root"};
constexpr static auto treeName_1{"steponetree"};
constexpr static auto chainName_1{"steponechain"};

constexpr static auto fileName_2{"steptwo.root"};
constexpr static auto treeName_2{"steptwotree"};
constexpr static auto chainName_2{"steptwochain"};

void test_ttree()
{
    auto file = std::make_unique<TFile>(fileName);
    std::unique_ptr<TTree> tree{file->Get<TTree>(treeName)};

    tree->Print();
    tree->Scan("genEvents.Weight()");
}

void test_tchain_same_name()
{
    TChain c{treeName};
    c.Add(fileName);
    c.Scan("genEvents.Weight()");
}

void test_tchain_different_name_scan_direct()
{
    TChain c{chainName};
    c.Add((std::string{fileName} + "?#" + treeName).c_str());
    c.Scan("genEvents.Weight()");
}

void test_tchain_different_name_scan_with_chain_name()
{
    TChain c{chainName};
    c.Add((std::string{fileName} + "?#" + treeName).c_str());
    c.Scan((std::string{chainName} + ".genEvents.Weight()").c_str());
}

void test()
{
    // step zero
    write_data(fileName_0_0, treeName_0, 0, 5);
    write_data(fileName_0_1, treeName_0, 5, 10);
    auto chain0 = std::make_unique<TChain>(chainName_0);
    chain0->Add((std::string{fileName_0_0} + "?#" + treeName_0).c_str());
    chain0->Add((std::string{fileName_0_1} + "?#" + treeName_0).c_str());

    // chain0->Scan("stepzerochain.genEvents.Weight()");

    // step one
    write_data(fileName_1, treeName_1, 10, 20);
    auto chain1 = std::make_unique<TChain>(chainName_1);
    chain1->Add((std::string{fileName_1} + "?#" + treeName_1).c_str());
    chain1->LoadTree(0);
    chain1->GetTree()->AddFriend(chain0.get());

    chain1->Scan(
        "steponechain.genEvents.Weight():stepzerochain.genEvents.Weight()",
        "",
        "colsize=35 precision=4");

    // step two
    write_data(fileName_2, treeName_2, 20, 30);
    auto chain2 = std::make_unique<TChain>(chainName_2);
    chain2->Add((std::string{fileName_2} + "?#" + treeName_2).c_str());
    chain2->LoadTree(0);
    chain2->GetTree()->AddFriend(chain1.get());

    chain2->Scan(
        "steptwochain.genEvents.Weight():steponechain.genEvents.Weight():stepzerochain.genEvents.Weight()",
        "",
        "colsize=35 precision=4");
}

int main()
{
    test();
}
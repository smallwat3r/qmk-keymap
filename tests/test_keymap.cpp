#include <fstream>
#include <regex>
#include <string>
#include <vector>
#include "typist.hpp"

struct Case {
    const char *keys; // see typist.hpp
    const char *text;
};

class KeymapTest : public Typist {
   protected:
    template <size_t N>
    void expect(const Case (&cases)[N]) {
        for (const Case &c : cases) {
            EXPECT_EQ(type(c.keys), c.text) << "typing " << c.keys;
        }
    }

    // The text on screen shortly after pressing a last key, still down.
    std::string type_then_press(const std::string &keys, char last) {
        type("");
        play(keys);
        press(last);
        idle_for(60);
        const std::string text = host().text();
        release(last);
        idle_for(300);
        return text;
    }
};

TEST_F(KeymapTest, TextCombos) {
    expect({
        {"[ts]e", "the"},
        {"[ws]o", "who"},
        {"[rc]own", "brown"},
        {"[un]", "you"},
        {"act[he]", "action"},
        {"typ[ni]", "typing"},
        {"fi[rs]", "fish"},
        {"[wg]", "smallwat3r"},
        {"foo[wc]", "foo.com"},
    });
}

TEST_F(KeymapTest, SentenceCase) {
    expect({
        {"it is you. see it", "it is you. See it"},
        {"it is [un]. see it", "it is you. See it"},
        {"ok it. [un]. see it", "ok it. You. See it"},
        {"ok it. [ts]e one", "ok it. The one"},
        {"ok it. [rs]e is", "ok it. She is"},
        {"fi[rs]. ok", "fish. Ok"},
        {"ok it. [wg] is. ok", "ok it. smallwat3r is. Ok"},
        {"see [wg]. ok", "see smallwat3r. Ok"},
    });
}

TEST_F(KeymapTest, SentenceCaseSkipsAbbreviations) {
    expect({
        {"one vs. two", "one vs. two"},
        {"one etc. two", "one etc. two"},
        {"one cf. two", "one cf. two"},
        {"one approx. two", "one approx. two"},
        {"one index. two", "one index. Two"},
    });
}

TEST_F(KeymapTest, ShiftAndCapsWord) {
    expect({
        {"[rts]ab", "Ab"},
        {"[rts][ts]e", "The"},
        {"W(o)k", "Ok"},
        {"[sn][ts]is is", "THIS is"},
    });
}

TEST_F(KeymapTest, AutocorrectSeesTextCombos) {
    expect({
        {"afther all", "after all"},
        {"af[ts]er all", "after all"},
        {"addt[he] ", "addition "},
        {"ok it. [ws]ihc ", "ok it. Which "},
        {"a [ws]im ", "a whim "},
        {"a[ts]<bsp><bsp>dd ", "add "},
    });
}

TEST_F(KeymapTest, AutocorrectLeavesValidWords) {
    static const std::vector<std::string> words = {
        "overridden", "ageing",  "hallways",  "folate",  "intellisense", "dont",     "fonction",
        "choses",     "adresse", "commettre", "aboutit", "ajuster",      "incluent", "enfreindre"};
    for (const std::string &word : words) {
        EXPECT_EQ(type(word + " "), word + " ");
    }
}

// Else the letters left behind would join the next word, and could make a typo.
TEST_F(KeymapTest, AutocorrectForgetsTheWordOnOsKeys) {
    expect({
        {"eveS(T(<bsp>))every ", "eve{Alt+BSPC}every "},
        {"requ~<spc>(<bsp>)required ", "requ{Alt+BSPC}required "},
        {"requS(T(y))required ", "requ{Alt+LEFT}required "},
        {"requ<tab>(r)required ", "requ{Cmd+x}required "},
    });
}

// Also fails when autocorrect_data.h is behind the dictionary.
TEST_F(KeymapTest, AutocorrectFixesTheDictionary) {
    static const std::regex entry(R"(^:?([a-z']+):?\s+->\s+(.*\S)\s*$)");
    static const std::regex th("th"), wh("wh"), br("br"), you("you"), ion("ion"), ing("ing");

    std::ifstream dictionary(AUTOCORRECT_DICTIONARY);
    std::string   line;
    size_t        count = 0;
    while (std::getline(dictionary, line)) {
        std::smatch match;
        if (!std::regex_match(line, match, entry)) continue;
        ++count;
        const std::string typo = match[1], correction = match[2].str() + " ";
        EXPECT_EQ(type(typo + " "), correction) << "typing " << typo;

        std::string combos = std::regex_replace(typo, you, "[un]");
        combos             = std::regex_replace(combos, ion, "[he]");
        combos             = std::regex_replace(combos, ing, "[ni]");
        combos             = std::regex_replace(combos, th, "[ts]");
        combos             = std::regex_replace(combos, wh, "[ws]");
        combos             = std::regex_replace(combos, br, "[rc]");
        if (combos != typo) {
            EXPECT_EQ(type(combos + " "), correction) << "typing " << combos;
        }
    }
    EXPECT_GT(count, 1000u) << "in " AUTOCORRECT_DICTIONARY;
}

class AccentTest : public KeymapTest, public testing::WithParamInterface<bool> {
   protected:
    void SetUp() override {
        KeymapTest::SetUp();
        if (GetParam()) plug_into(LINUX);
    }
};

INSTANTIATE_TEST_SUITE_P(Hosts, AccentTest, testing::Bool(),
                         [](const auto &info) { return info.param ? "Linux" : "Mac"; });

TEST_P(AccentTest, FollowShiftCapsWordAndSentenceCase) {
    expect({
        {"P(aoienfl,dhyu.)", "àâçéèêëîïôùûœ"},
        {"P(wr)", "«»"},
        {"[rts]P(ea)", "Éà"},
        {"W(P(aoienf,hyu.))", "ÀÂÇÉÈÊÎÔÙÛŒ"},
        {"I(P(ld))", "ËÏ"},
        {"W(P(e))t", "Ét"},
        {"[sn]cafP(e)s ok", "CAFÉS ok"},
        {"oui. P(a) moi", "oui. À moi"},
        {"un cafP(e). [rt]ien", "un café. Bien"},
        {"<ent>(da)", "£#"},
    });
}

TEST_F(KeymapTest, HoldsWhileTyping) {
    expect({
        {"cafP(e)", "café"},
        {"opP(e)ra", "opéra"}, // P tapped then held
        {"uW(i)", "uI"},
        {"apiI(k)ey", "apiKey"}, // I tapped then held
        {"newW(i)", "newI"},     // W tapped then held
        {"aE(t)", "a="},
        {"veE(t)", "ve="}, // E tapped then held
        {"orR(n)", "or:"}, // R tapped then held
        {"toS(y)", "to{LEFT}"},
        {"isS(y)", "is{LEFT}"}, // S tapped then held
        {"oT(n)", "o4"},
        {"atT(n)", "at4"}, // T tapped then held
        {"o<ent>(t)", "o="},
    });
}

TEST_F(KeymapTest, FlowTap) {
    expect({
        {"oN(e)", "one"},
        {"o~N(e)", "o"}, // moves the mouse
        {"oK(a)", "oka"},
        {"o~K(a)", "o{Ctrl+a}"},
    });

    // Straight after a letter, the next one is typed before its key is released.
    EXPECT_EQ(type_then_press("o", 'k'), "ok");
    EXPECT_EQ(type_then_press("o", 'e'), "o");
}

TEST_F(KeymapTest, PagesOnNav2) {
    expect({
        {"S(T(,))", "{PGDN}"},
        {"S(T(.))", "{PGUP}"},
    });
}

TEST_F(KeymapTest, EscapeComboOfGamStaysOffNum) {
    expect({
        {"T([nae])", "456"},
        {"[gi][nae]<bsp>ok", "{ESC}ok"},
    });
}

TEST_F(KeymapTest, CombosOfGam) {
    expect({
        {"[gi][mc]", "`"},
        {"[gi][fo]", "{F3}"},
        {"[gi]<bsp>[ldp]", "z"},
        {"[gi]<bsp>[gi][nae]", "{ESC}"},
    });
}

// Waiting for a combo would make moving and jumping lag. Only the keys of the
// GAM combos have to, all the others are here, named after BASE.
TEST_F(KeymapTest, GamKeysAreInstant) {
    type("[gi]");
    for (const char key : std::string("ldpwrtsgk\t_uyih,.\n")) {
        press(key);
        EXPECT_FALSE(host().all_released()) << "the key of '" << key << "' waits";
        idle_for(60);
        release(key);
        idle_for(60);
    }
}

TEST_F(KeymapTest, ShortcutsFollowTheComputer) {
    static const std::string COPY      = "<tab>(t)";
    static const std::string WORD_LEFT = "S(T(y))";
    static const std::string SWAP      = "<bsp>([fou])";

    EXPECT_EQ(type(COPY), "{Cmd+c}");
    EXPECT_EQ(type(WORD_LEFT), "{Alt+LEFT}");
    plug_into(LINUX);
    EXPECT_EQ(type(COPY), "{Ctrl+c}");
    EXPECT_EQ(type(WORD_LEFT), "{Ctrl+LEFT}");

    // The swap is remembered for the computer it was pressed on alone.
    type(SWAP);
    EXPECT_EQ(type(COPY), "{Cmd+c}");
    plug_into(MAC);
    EXPECT_EQ(type(COPY), "{Cmd+c}");
    plug_into(LINUX);
    EXPECT_EQ(type(COPY), "{Cmd+c}");
    type(SWAP);
    EXPECT_EQ(type(COPY), "{Ctrl+c}");
}

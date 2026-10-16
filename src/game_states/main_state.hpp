#ifndef MAIN_STATE_HPP
#define MAIN_STATE_HPP

#include <algorithm>
#include <cmath>
#include <array>
#include <random>
#include <string>
#include <unordered_set>
#include <optional>

#include "core/game_state.hpp"
#include "core/l_texture.hpp"
#include "utils/state.hpp"
#include "game_states/exit_state.hpp"
#include "game_states/index_state.hpp"
#include "core/l_timer.hpp"
#include "core/l_button.hpp"
#include "core/rgb.hpp"
#include "core/constants.hpp"

class MainState : public GameState
{
public:
    // Static accessor
    static MainState *get();

    // Transitions
    bool enter(AppState &app) override;
    bool exit(AppState &app) override;

    // Main loop functions
    void handleEvent(AppState &app, SDL_Event &e) override;
    void update(AppState &app) override;
    void render(AppState &app) override;

private:
    // Static instance
    static MainState sMainState;

    std::uint64_t mDurationNs{343ULL * 1'000'000'000ULL};
    LTimer mTimer;
    colorRGB mBgColor{0, 0, 0};
    colorRGB mCurrentColor{0, 0, 0};
    colorRGB mTargetBgColor{20, 30, 80};
    std::size_t mFrameCount{0};
    static constexpr float kSpriteSize{100.f};
    static constexpr std::size_t kStarCount{138};

    std::mt19937 gMt{std::random_device{}()};
    std::bernoulli_distribution gShouldWobble{0.01};
    std::normal_distribution<float> gWobbleAmount{0.f, 3.f};

    float wobble()
    {
        return gShouldWobble(gMt) ? gWobbleAmount(gMt) : 0.f;
    };

    std::array<SDL_FRect, 3>
        mFrames{{
            {0.f, 0.f, kSpriteSize, kSpriteSize},
            {100.f, 0.f, kSpriteSize, kSpriteSize},
            {200.f, 0.f, kSpriteSize, kSpriteSize},
        }};

    struct StarSprite
    {
        uint8_t id;
        float x;
        float y;
        float size;
        std::size_t frameOffset;
        std::uint8_t alphaOffset;
    };

    static std::string makeEdgeId(uint8_t a, uint8_t b)
    {
        if (a > b)
        {
            std::swap(a, b);
        }

        return std::to_string(a) + ":" + std::to_string(b);
    }
    std::unordered_set<std::string> mEdges{
        // alien fish.
        makeEdgeId(1, 2),
        makeEdgeId(1, 4),
        makeEdgeId(2, 3),
        makeEdgeId(2, 5),
        makeEdgeId(3, 6),
        makeEdgeId(5, 6),

        // Bottom-right constellation.
        makeEdgeId(101, 102),
        makeEdgeId(102, 104),
        makeEdgeId(103, 104),
        makeEdgeId(101, 103),
        makeEdgeId(103, 106),
        makeEdgeId(106, 107),

        // Constellation above and right of the central star.
        makeEdgeId(52, 53),
        makeEdgeId(53, 55),
        makeEdgeId(55, 56),
        makeEdgeId(55, 58),
        makeEdgeId(56, 78),
        makeEdgeId(58, 57),
        makeEdgeId(57, 79),
        makeEdgeId(78, 79),

        // V-shaped constellation below the central star.
        makeEdgeId(67, 127),
        makeEdgeId(127, 69),

        // Long hooked constellation.
        makeEdgeId(25, 26),
        makeEdgeId(26, 27),
        makeEdgeId(27, 20),
        makeEdgeId(20, 17),
        makeEdgeId(17, 18),
        makeEdgeId(20, 21),

        // Branching southern constellation.
        makeEdgeId(63, 122),
        makeEdgeId(122, 64),
        makeEdgeId(122, 121),
        makeEdgeId(122, 123),
        makeEdgeId(121, 123),
        makeEdgeId(122, 92),
        makeEdgeId(92, 91),
        makeEdgeId(91, 90)};
    std::unordered_set<std::string> mVisibleEdges;

    std::optional<uint8_t> mSelectedId1;
    std::optional<uint8_t> mSelectedId2;
    std::size_t mSelectionFramesRemaining{0};
    bool mSelectionJustCompleted{false};

    std::array<StarSprite, kStarCount> mStars{{
        // Upper left
        {0, 25.f, 39.f, 31.f, 0, 17},
        {1, 85.f, 111.f, 43.f, 1, 203},
        {2, 144.f, 68.f, 57.f, 1, 84},
        {3, 187.f, 134.f, 69.f, 2, 241},
        {4, 106.f, 185.f, 52.f, 2, 56},
        {5, 237.f, 91.f, 46.f, 0, 139},
        {6, 268.f, 171.f, 34.f, 1, 9},

        // Top right
        {7, 610.f, 64.f, 28.f, 2, 188},
        {8, 621.f, 72.f, 37.f, 0, 72},
        {9, 676.f, 134.f, 49.f, 0, 225},
        {10, 774.f, 173.f, 61.f, 1, 114},
        {11, 823.f, 136.f, 72.f, 1, 31},
        {12, 903.f, 151.f, 53.f, 2, 167},
        {13, 884.f, 78.f, 35.f, 0, 250},

        // Central
        {14, 392.f, 295.f, 38.f, 1, 96},
        {15, 370.f, 231.f, 52.f, 2, 44},
        {16, 476.f, 313.f, 67.f, 2, 213},
        {17, 535.f, 276.f, 79.f, 0, 128},
        {18, 552.f, 305.f, 63.f, 0, 7},
        {19, 442.f, 393.f, 58.f, 1, 179},
        {20, 532.f, 419.f, 46.f, 2, 61},
        {21, 553.f, 434.f, 33.f, 1, 236},

        // Lower left
        {22, 26.f, 485.f, 27.f, 2, 105},
        {23, 91.f, 538.f, 36.f, 0, 22},
        {24, 197.f, 574.f, 48.f, 0, 194},
        {25, 256.f, 657.f, 59.f, 1, 149},
        {26, 269.f, 633.f, 71.f, 1, 77},
        {27, 412.f, 599.f, 54.f, 2, 254},

        // Lower right
        {28, 655.f, 552.f, 31.f, 0, 36},
        {29, 760.f, 548.f, 42.f, 1, 163},
        {30, 813.f, 624.f, 55.f, 2, 91},
        {31, 912.f, 683.f, 29.f, 0, 218},

        // random
        {32, 25.f, 369.f, 24.f, 1, 12},
        {33, 33.f, 737.f, 31.f, 2, 173},
        {34, 117.f, 452.f, 20.f, 0, 67},
        {35, 142.f, 275.f, 27.f, 2, 232},
        {36, 211.f, 491.f, 22.f, 1, 119},
        {37, 312.f, 250.f, 30.f, 0, 28},
        {38, 339.f, 505.f, 19.f, 2, 201},
        {39, 405.f, 137.f, 25.f, 1, 154},
        {40, 406.f, 741.f, 32.f, 0, 5},
        {41, 446.f, 195.f, 21.f, 2, 186},
        {42, 533.f, 583.f, 28.f, 1, 83},
        {43, 555.f, 487.f, 18.f, 0, 247},
        {44, 606.f, 193.f, 26.f, 2, 48},
        {45, 690.f, 728.f, 23.f, 1, 132},
        {46, 725.f, 341.f, 29.f, 0, 211},
        {47, 792.f, 428.f, 20.f, 2, 70},
        {48, 805.f, 291.f, 25.f, 1, 159},
        {49, 926.f, 506.f, 19.f, 0, 24},
        {50, 917.f, 386.f, 27.f, 2, 228},
        {51, 995.f, 243.f, 17.f, 1, 101},

        // Eastern cluster 2
        {52, 1104.f, 100.f, 34.f, 0, 47},
        {53, 1115.f, 161.f, 51.f, 1, 186},
        {54, 1173.f, 113.f, 29.f, 2, 73},
        {55, 1265.f, 155.f, 66.f, 0, 229},
        {56, 1398.f, 125.f, 43.f, 1, 118},
        {57, 1456.f, 218.f, 58.f, 2, 14},
        {58, 1284.f, 274.f, 37.f, 0, 201},

        // Southern cluster 2
        {59, 141.f, 831.f, 30.f, 1, 92},
        {60, 233.f, 884.f, 47.f, 2, 238},
        {61, 273.f, 927.f, 63.f, 0, 35},
        {62, 459.f, 912.f, 38.f, 1, 174},
        {63, 493.f, 1021.f, 55.f, 2, 66},
        {64, 660.f, 1064.f, 28.f, 0, 215},
        {65, 763.f, 939.f, 44.f, 1, 126},

        // Southeastern cluster 2
        {66, 923.f, 818.f, 35.f, 2, 8},
        {67, 980.f, 877.f, 53.f, 0, 159},
        {68, 1084.f, 795.f, 26.f, 1, 243},
        {69, 1203.f, 926.f, 69.f, 2, 81},
        {70, 1276.f, 875.f, 41.f, 0, 192},
        {71, 1396.f, 952.f, 57.f, 1, 52},
        {72, 1426.f, 1083.f, 32.f, 2, 222},

        // random
        {73, 1021.f, 503.f, 19.f, 0, 103},
        {74, 1167.f, 465.f, 24.f, 2, 11},
        {75, 1259.f, 625.f, 21.f, 1, 167},
        {76, 1374.f, 503.f, 27.f, 0, 249},
        {77, 918.f, 1089.f, 18.f, 2, 61},

        // Far-eastern cluster 3
        {78, 1541.f, 120.f, 32.f, 0, 44},
        {79, 1629.f, 218.f, 48.f, 1, 193},
        {80, 1761.f, 167.f, 27.f, 2, 79},
        {81, 1837.f, 238.f, 61.f, 0, 231},
        {82, 1864.f, 211.f, 39.f, 1, 116},
        {83, 2013.f, 252.f, 54.f, 2, 18},
        {84, 2122.f, 255.f, 33.f, 0, 205},
        {85, 2134.f, 339.f, 45.f, 1, 67},
        {86, 2078.f, 441.f, 24.f, 2, 151},
        {87, 1906.f, 394.f, 36.f, 0, 247},

        // Deep southern cluster 3
        {88, 133.f, 1199.f, 29.f, 1, 97},
        {89, 226.f, 1295.f, 46.f, 2, 214},
        {90, 367.f, 1255.f, 35.f, 0, 32},
        {91, 455.f, 1339.f, 64.f, 1, 178},
        {92, 582.f, 1319.f, 42.f, 2, 69},
        {93, 749.f, 1451.f, 55.f, 0, 239},
        {94, 866.f, 1383.f, 31.f, 1, 121},
        {95, 1022.f, 1472.f, 49.f, 2, 9},
        {96, 1225.f, 1558.f, 37.f, 0, 188},
        {97, 1406.f, 1607.f, 26.f, 1, 54},

        // Far southeastern cluster 3
        {98, 1574.f, 1162.f, 34.f, 2, 225},
        {99, 1624.f, 1273.f, 52.f, 0, 83},
        {100, 1716.f, 1224.f, 28.f, 1, 164},
        {101, 1845.f, 1315.f, 67.f, 2, 21},
        {102, 1922.f, 1298.f, 41.f, 0, 201},
        {103, 2040.f, 1425.f, 58.f, 1, 74},
        {104, 2105.f, 1336.f, 30.f, 2, 246},
        {105, 2200.f, 1432.f, 44.f, 0, 109},
        {106, 2050.f, 1556.f, 36.f, 1, 183},
        {107, 1910.f, 1594.f, 25.f, 2, 38},

        // random 3
        {108, 1604.f, 673.f, 18.f, 0, 13},
        {109, 1666.f, 751.f, 23.f, 2, 172},
        {110, 1877.f, 553.f, 20.f, 1, 63},
        {111, 2012.f, 943.f, 27.f, 0, 234},
        {112, 2131.f, 698.f, 19.f, 2, 102},
        {113, 123.f, 1560.f, 22.f, 1, 194},
        {114, 672.f, 1610.f, 17.f, 0, 49},
        {115, 1372.f, 1213.f, 24.f, 2, 219},
        {116, 2200.f, 1086.f, 21.f, 1, 88},

        // Southwestern cluster 4
        {117, 65.f, 978.f, 28.f, 0, 142},
        {118, 222.f, 1017.f, 43.f, 1, 27},
        {119, 240.f, 1124.f, 56.f, 2, 211},
        {120, 374.f, 1017.f, 32.f, 0, 75},
        {121, 460.f, 1137.f, 48.f, 1, 188},
        {122, 589.f, 1106.f, 24.f, 2, 16},
        {123, 667.f, 1205.f, 39.f, 0, 233},

        // South-central cluster 4
        {124, 770.f, 1047.f, 35.f, 1, 91},
        {125, 895.f, 1094.f, 52.f, 2, 204},
        {126, 976.f, 1053.f, 27.f, 0, 41},
        {127, 1077.f, 1142.f, 61.f, 1, 169},
        {128, 1229.f, 1126.f, 31.f, 2, 7},
        {129, 1329.f, 1233.f, 46.f, 0, 226},
        {130, 1458.f, 1110.f, 25.f, 1, 113},

        // Southeastern middle cluster 4
        {131, 1512.f, 899.f, 30.f, 2, 58},
        {132, 1611.f, 926.f, 49.f, 0, 197},
        {133, 1748.f, 866.f, 23.f, 1, 22},
        {134, 1825.f, 982.f, 57.f, 2, 241},
        {135, 1944.f, 940.f, 34.f, 0, 84},
        {136, 2090.f, 1136.f, 45.f, 1, 154},
        {137, 2165.f, 981.f, 26.f, 2, 12},
    }};

    static constexpr std::uint64_t kAnimationFps{1};
    static constexpr std::uint64_t kFrameDurationNs{
        1'000'000'000ULL / kAnimationFps};

    LTexture mStarSpriteTexture;
    std::array<LButton, kStarCount> mClickableStars;

    double lerp(std::uint64_t elapsedNs, colorRGB &currentColor);

    bool mShowMapTexture{false};
    LTexture mMapTexture;

    LTexture mCenterStarTexture;

    // Private constructor
    MainState();
};

#endif

#pragma once

#include "imgui_tree_view.h"
#include "migration/migration.h"

struct Size_t
{
    int width = 32;
    int height = 32;
};

struct Coordinate_t
{
    int x;
    int y;

    Coordinate_t() = default;
    Coordinate_t(int x, int y): x(x), y(y) {};
};

struct Position_t
{
    std::string anchor = "Centre";
    Coordinate_t offset;
};

struct TextStyle_t
{
    std::string fontSource = "Default font";
    std::string font;
    
    std::string fontSizeSource = "Default font size";
    float fontSize = 10.0f;
    
    std::string colorSource = "Default color";
    ImColor color = ImColor(255, 255, 255, 255);
    
    std::string decoratorSource = "Default decorators";
    bool shadow = false;
    ImColor shadowColor = ImColor(0, 0, 0, 255);
    bool outline = false;
    ImColor outlineColor = ImColor(0, 0, 0, 255);
};

struct Trigger_t
{
    std::string category;
    std::string effect;
    std::string condition;
    float threshold = 0.0f;
    float thresholdMax = 0.0f;
};

struct File_t
{
    std::string source = "File";
    std::string path;
};

struct Icon_t
{
    File_t file;
    Trigger_t trigger;

    /* Dynamic identifier. */
    TreeNodeUID id;
};

struct IconTextTrigger_t
{
    std::string source = "Default trigger";
    std::string condition = "<Inherit From Parent>";
    float threshold = 0.0f;
    float thresholdMax = 0.0f;
};

struct IconText_t
{
    std::string positionSource = "Default position";
    Position_t position;
    TextStyle_t textStyle;
    std::string textFormatSource = "Default precision";
    int textFormatPrecision = 1;
    IconTextTrigger_t trigger;
};

struct IconSingle_t
{
    Size_t size;
    Position_t position;
    Icon_t icon;
    
    bool showDuration = false;
    IconText_t durationText;

    bool showStacks = false;
    IconText_t stacksText;
};

struct IconList_t
{
    Size_t size;
    Position_t position;
    std::string listLength;
    std::string listDirection;
    int listSpacing;
    std::vector<Icon_t> list;
    
    bool showDuration = false;
    IconText_t durationText;
    
    bool showStacks = false;
    IconText_t stacksText;
};

struct Rectangle_t
{
    Size_t dimensions = { 28, 28 };
    int rounding = 4;
    ImColor color = ImColor(0, 0, 0, 32);
    int borderThickness = 1;
    ImColor borderColor = ImColor(0, 0, 0, 16);
};

struct Line_t
{
    std::string style = "Solid";
    int length = 200;
    int thickness = 1;
    ImColor color = ImColor(0, 0, 0, 32);
};

struct Bracket_t
{
    Line_t line;
    int margin = 0;
    int outerArmLength = 10;
    int innerArmLength = 0;
    bool shadow = false;
    ImColor shadowColor = ImColor(0, 0, 0, 255);
    bool outline = false;
    ImColor outlineColor = ImColor(0, 0, 0, 255);
};

struct NineSlice_t
{
    File_t file;
    int sliceTop = 8;
    int sliceRight = 8;
    int sliceBottom = 8;
    int sliceLeft = 8;
    float scale = 1.0f;
    std::string edgeMode = "Stretch";
    int outset = 0;
};

struct BorderIndicator_t
{
    ImColor color = ImColor(255, 255, 255);
    float colorBlend = 1.0f; /* Tint strength for "Textured" borders [0, 1]. */

    std::string style = "Default style";
    std::string customStyle = "Simple";
    int thickness = 1; /* Used for "Simple" borders. */
    NineSlice_t nineSlice; /* Used for "Textured" borders. */

    Trigger_t trigger;
};

struct ColourIndicator_t
{
    ImColor color = ImColor(255, 255, 255, 255);
    Trigger_t trigger;
};

struct GlowIndicator_t
{
    ImColor color = ImColor(255, 255, 255, 255);
    std::string position = "Inner";
    bool directionTop = true;
    bool directionBottom = true;
    bool directionLeft = true;
    bool directionRight = true;
    std::string thicknessType = "Pixels";
    float thickness = 20.f;
    float hardness = 0.0f;
    Trigger_t trigger;
};

struct TextIndicator_t
{
    Position_t position;
    std::string textContent = "Character name";
    std::string textCustom;
    
    std::string fontType = "Default font";
    std::string font;
    
    std::string fontSizeType = "Default font size";
    float fontSize = 10.0f;
    
    std::string colorType = "Default color";
    ImColor color = ImColor(255, 255, 255, 255);
    
    std::string decoratorsType = "Default decorators";
    bool shadow = false;
    ImColor shadowColor = ImColor(0, 0, 0, 255);
    bool outline = false;
    ImColor outlineColor = ImColor(0, 0, 0, 255);
    
    std::string widthType = "None";
    float widthValue = 0.0f;
    Trigger_t trigger;
};

struct BarIndicator_t
{
    Position_t position;
    Size_t size = { 100, 20 };
    ImColor backgroundColor = ImColor(0, 0, 0, 255);
    ImColor foregroundColor = ImColor(0, 255, 0, 255);
    int rounding = 4;
    int borderThickness = 1;
    ImColor borderColor = ImColor(0, 0, 0, 255);
    std::string dataSource = "Health percentage";
    std::string dataEffect;
    float dataMaxValue = 0.0f;
    Trigger_t trigger;
};

struct ThresholdIndicator_t
{
    float percentage = 50.0f;
    bool stretchToFitHeight = true;
    Line_t line;
    Trigger_t trigger;

    ThresholdIndicator_t()
    {
        line.color = ImColor(255, 255, 255, 255);
        line.thickness = 1;
        line.length = 20;
    }
};

struct PortraitIndicator_t
{
    Position_t position;
    Size_t size = { 32, 32 };
    std::string resolution = "Automatic";
    int rounding = 0;
    Trigger_t trigger;
};

// Forward declare so that Group_t can both be and contain an Indicator_t.
struct Indicator_t;

struct Group_t
{
    Trigger_t trigger;
    bool priorityGroup = false;
    std::vector<Indicator_t> indicators;
};

struct Indicator_t
{
    bool enabled;
    std::string name;
    std::string type;
    
    /* Content types. */
    IconSingle_t iconSingle;
    IconList_t iconList;
    BorderIndicator_t border;
    Group_t group;
    ColourIndicator_t colour;
    GlowIndicator_t glow;
    TextIndicator_t text;
    BarIndicator_t bar;
    ThresholdIndicator_t threshold;
    PortraitIndicator_t portrait;

    /* Dynamic identifier. */
    TreeNodeUID id;
};

struct PlayerFrameProperties_t
{
    /* Shape */
    int width = 200;
    int height = 60;
    int rounding = 4;

    /* Border */
    std::string borderStyle = "Simple";
    ImColor borderColor = ImColor(0, 0, 0);
    float borderColorBlend = 0.0f; /* Tint strength for "Textured" borders [0, 1]. */
    int borderThickness = 1; /* Used for "Simple" borders. */
    NineSlice_t borderNineSlice; /* Used for "Textured" borders. */

    /* Advanced */
    std::string shroudMode = "Default";
};

struct SubgroupHeaderProperties_t
{
    std::string visibility = "Always show";
    std::string position = "External";
    std::string type = "Rectangle";

    std::string anchor;
    std::string alignment = "Centre";
    bool stretchToFitWidth = true;
    bool stretchToFitHeight = true;
    Coordinate_t offset;
    int spacing = 0;

    Rectangle_t rectangle;
    Line_t line;
    Bracket_t bracket;

    TextStyle_t textStyle;
    Position_t textPosition;
};

struct SquadManagerProperties_t
{
    bool allowDragDropWithoutKeybind = true;
    bool allowMoveWithoutKeybind = false;
    bool allowResizeWithoutKeybind = false;
};

struct GridProperties_t
{
    std::string frameDirection = "Left-to-right";
    std::string squadDirection = "Top-to-bottom";
    int maxRows = 5;
    int maxColumns = 10;
    int spacingVertical = 4;
    int spacingHorizontal = 4;
    PlayerFrameProperties_t playerFrames;
    SubgroupHeaderProperties_t subgroupHeader;
    SquadManagerProperties_t squadManager;
};

struct RadialProperties_t
{
    float sectorRadiusInner = 60;
    float sectorRadiusOuter = 180;
    int sectorCountMin = 4;
    int sectorCountMax = 10;
    int itemSpacing = 4;
};

struct Layout_t
{
    std::string type = "Grid";
    std::string sortBy = "Default";
    GridProperties_t grid;
    RadialProperties_t radial;
};

struct LayoutConfig_t
{
    int schemaVersion = Migration::SCHEMA_VERSION;
    std::string name;
    std::string colors = "Default";
    Position_t position;
    Layout_t layout;
    std::vector<Indicator_t> indicators;

    /* Dynamic identifier. */
    TreeNodeUID id;

    /* Preview state. */
    TreeNodeUID previewNodeId = TreeNodeUID::NONE;
};

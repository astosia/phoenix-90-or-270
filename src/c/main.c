#include <pebble.h>
#include "main.h"
#include "weekday.h"
#include "effect_layer.h"
#include <pebble-fctx/fctx.h>
#include <pebble-fctx/fpath.h>
#include <pebble-fctx/ffont.h>

#define ROUND_VERTICAL_PADDING 15

//Static and initial vars
static GFont 
  FontDate, FontWeather, FontSteps, FontIcon, FontIcon2, FontCity, FontWeatherIcons, FontWind;
char
  tempstring[15], 
//  condstring[44], 
  citistring[15], 
  windstring[15],
  windavestring[15], 
  sunsetstring[15], 
  sunrisestring[15], 
  sunsetstring12[15], 
  sunrisestring12[15], 
  iconnowstring[8], 
  iconforestring[8], 
  windiconnowstring[8], 
  windiconavestring[8], 
  templowstring[15], 
  temphistring[15];


#define CACHE_TEMPNOW  2000
#define CACHE_ICONNOW  2001
#define CACHE_ICONFORE 2002
#define CACHE_WINDNOW  2003
#define CACHE_WINDAVE  2004
#define CACHE_TEMPHI 2005
#define CACHE_WINDDIRNOW 2006
#define CACHE_WINDDIRAVE 2007
#define CACHE_SUNSET 2008
#define CACHE_SUNRISE 2009
#define CACHE_TEMPLO 2010
#define CACHE_CITY 2011
#define CACHE_WEATHER_TIME 2012
#define CACHE_SUNSET12 2013
#define CACHE_SUNRISE12 2014


FFont* time_font;

static Window * s_window;

EffectLayer* effect_layer;
EffectLayer* effect_layer_2; //rotation effect layer


// GColor color_loser;
// GColor color_winner;

static Layer * s_canvas_to_be_rotated;
static Layer * s_canvas;
static Layer * s_canvas_sunset_icon;
static Layer * s_canvas_bt_icon;

Layer * hour_area_layer;
Layer * minute_area_layer;
static TextLayer *s_step_layer;


static int s_hours, s_minutes, s_weekday, s_day, s_loop, s_countdown;
static int s_suncalc_countdown;
// Suncalc-only refresh period (minutes) used when weather is disabled.
// Sunrise/sunset drift by well under a minute per day at almost any
// latitude, so there's no need to poll it as often as full weather.
#define SUNCALC_UPDATE_MINUTES 180



typedef struct {
  int hour_x_adjust;
  int hour_y_adjust;
  int min_x_adjust;
  int min_y_adjust;
  GRect MediumBand[1];
  GRect WindKtsNowRect[1];
  GRect WindDirNowRect[1];
  GRect TempRect[1];
  GRect IconNowRect[1];
  GRect CondRect[1];
  GRect IconForeRect[1];
  GRect TempLowRect[1];
  GRect WindDirAveRect[1];
  GRect WindKtsAveRect[1];
  GRect DateRect[1];
  GRect SunsetRect[1];
  GRect CitiRect[1];
  GRect BatteryRect[1];
  GRect SunsetIconRect[1];
  GRect BTIconRect[1];

  GRect Steps[1];
} UIConfig;

#ifdef PBL_PLATFORM_EMERY
#define width  200
#define height 228
#define textboxheight 28
#define textboxwidth 40
static const UIConfig config = {
  .hour_x_adjust =     textboxwidth/2 + 1,
  .hour_y_adjust =                                0,
  .min_x_adjust =      textboxwidth/2 + 1,
  .min_y_adjust =                                 0,
  .MediumBand =     {{{0,                         0},         {width,                 height}}},

  .WindKtsNowRect = {{{-2,                        16},        {width/2,               textboxheight}}},
  .WindDirNowRect = {{{width/2+2,                 16},        {width/2,               textboxheight}}},
  .TempRect =       {{{width/2-textboxwidth/2,    38},        {textboxwidth,          textboxheight}}},
  .IconNowRect =    {{{width/2-textboxwidth*2/3,  68},        {textboxwidth*4/3,      textboxheight*2}}},
  .CondRect =       {{{width/2-textboxwidth/2,    98},        {textboxwidth,          textboxheight}}},
  .IconForeRect =   {{{width/2-textboxwidth*2/3,  128},        {textboxwidth*4/3,      textboxheight*2}}},
  .TempLowRect =    {{{width/2-textboxwidth/2,    158},       {textboxwidth,          textboxheight}}},
  .WindDirAveRect = {{{width/2+2,                 182},       {width/2,               textboxheight}}},
  .WindKtsAveRect = {{{-2,                        182},       {width/2,               textboxheight}}},

  .DateRect =       {{{96+41,                     126+45},    {textboxwidth*4/3 + 6,  textboxheight}}},
  .SunsetRect =     {{{22+8,                      126+45},    {width/2,               textboxheight}}},
  .CitiRect =       {{{0,                         height-16}, {width,                 textboxheight-14}}},
  .BatteryRect =    {{{0,                         22},        {width/2,               textboxheight}}},
  .SunsetIconRect = {{{0,                         128+3+45},  {textboxwidth*2/3,      textboxheight}}},
  .BTIconRect =     {{{0,                         128+3+45},  {textboxwidth*2/3,      textboxheight}}},

  .Steps =          {{{width/2,                   22},        {width/2,               textboxheight}}}
};
#elif defined(PBL_PLATFORM_GABBRO)
#define width  260
#define height 260
#define textboxheight 28
#define textboxwidth 42
static const UIConfig config = {
  .hour_x_adjust =     textboxwidth/2 + 1,
  .hour_y_adjust =                               0,
  .min_x_adjust =      textboxwidth/2 + 1,
  .min_y_adjust =                                0,
  .MediumBand =     {{{0,                        0},        {width,                 height}}},

  .WindKtsNowRect = {{{width/2-textboxwidth/2,   2},        {textboxwidth,          textboxheight}}},
  .WindDirNowRect = {{{width/2-textboxwidth/2,  28},        {textboxwidth,          textboxheight}}},
  .TempRect =       {{{width/2-textboxwidth/2,  48},        {textboxwidth,          textboxheight}}},
  .IconNowRect =    {{{width/2-textboxwidth*2/3,80},        {textboxwidth*4/3,      textboxheight*2}}},
  .CondRect =       {{{width/2-textboxwidth/2,  112},        {textboxwidth,          textboxheight}}},
  .IconForeRect =   {{{width/2-textboxwidth*2/3,144},       {textboxwidth*4/3,      textboxheight*2}}},
  .TempLowRect =    {{{width/2-textboxwidth/2,  176},       {textboxwidth,          textboxheight}}},
  .WindDirAveRect = {{{width/2-textboxwidth/2,  204},       {textboxwidth,          textboxheight}}},
  .WindKtsAveRect = {{{width/2-textboxwidth/2,  228},       {textboxwidth,          textboxheight}}},

  .DateRect =       {{{width/2+18,              132+64},    {textboxwidth*4/3 +6,   textboxheight}}},
  .SunsetRect =     {{{12,                      132+64},    {width/2-textboxwidth,  textboxheight}}},
  .CitiRect =       {{{12,                      30},        {width/2-textboxwidth,  textboxheight}}},
  .BatteryRect =    {{{width/2+18,              152+64},    {width,                 textboxheight+2}}},
  .SunsetIconRect = {{{24+10,                   136+64},    {textboxwidth*2/3,      textboxheight}}},
  .BTIconRect =     {{{24+10,                   136+64},    {textboxwidth*2/3,      textboxheight}}},

  .Steps =          {{{width/2+18,              26},        {width,                 textboxheight}}}
};
#elif defined(PBL_ROUND)
#define width  180
#define height 180
#define textboxheight 20
#define textboxwidth 30
static const UIConfig config = {
  .hour_x_adjust =     textboxwidth/2 - 1,
  .hour_y_adjust =                               0,
  .min_x_adjust =      textboxwidth/2 - 1,
  .min_y_adjust =                                0,
  .MediumBand =     {{{0,                        0},        {width,                 height}}},

  .WindKtsNowRect = {{{width/2-textboxwidth/2,   2},        {textboxwidth,          textboxheight}}},
  .WindDirNowRect = {{{width/2-textboxwidth/2,  20},        {textboxwidth,          textboxheight}}},
  .TempRect =       {{{width/2-textboxwidth/2,  34},        {textboxwidth,          textboxheight}}},
  .IconNowRect =    {{{width/2-textboxwidth*2/3,56},        {textboxwidth*4/3,      textboxheight*2}}},
  .CondRect =       {{{width/2-textboxwidth/2,  78},        {textboxwidth,          textboxheight}}},
  .IconForeRect =   {{{width/2-textboxwidth*2/3,100},       {textboxwidth*4/3,      textboxheight*2}}},
  .TempLowRect =    {{{width/2-textboxwidth/2,  122},       {textboxwidth,          textboxheight}}},
  .WindDirAveRect = {{{width/2-textboxwidth/2,  142},       {textboxwidth,          textboxheight}}},
  .WindKtsAveRect = {{{width/2-textboxwidth/2,  158},       {textboxwidth,          textboxheight}}},

  .DateRect =       {{{width/2+12,              132},       {textboxwidth*4/3 +6,   textboxheight}}},
  .SunsetRect =     {{{18,                      132},       {(width/2)-32,          textboxheight}}},
  .CitiRect =       {{{18,                      30},        {(width/2)-32,          textboxheight}}},
  .BatteryRect =    {{{width/2+12,              150},       {width,                 textboxheight+2}}},
  .SunsetIconRect = {{{24,                      136},       {20,                    textboxheight}}},
  .BTIconRect =     {{{24,                      136},       {20,                    textboxheight}}},

  .Steps =          {{{width/2+12,              26},        {width,                 textboxheight}}}
};
#else // Default for other platforms, aka flint, diorite, aplite, basalt
#define width  144
#define height 168
#define textboxheight 20
#define textboxwidth 30
static const UIConfig config = {
  .hour_x_adjust =     textboxwidth/2 - 1,
  .hour_y_adjust =                          0,
  .min_x_adjust =      textboxwidth/2 - 1,
  .min_y_adjust =                           0,
  .MediumBand =     {{{0,                   0},         {width,       height}}},

  
  .WindDirNowRect = {{{width/2+2,           12},        {width/2,     textboxheight}}},
  .WindKtsNowRect = {{{-2,                  12},        {width/2,     textboxheight}}},
  .TempRect =       {{{width/2-15,          28},        {30,          textboxheight}}},
  .IconNowRect =    {{{width/2-20,          50},        {40,          textboxheight*2}}},
  .CondRect =       {{{width/2-15,          72},        {30,          textboxheight}}},
  .IconForeRect =   {{{width/2-20,          94},        {40,          textboxheight*2}}},
  .TempLowRect =    {{{width/2-15,          116},       {30,          textboxheight}}},
  .WindDirAveRect = {{{width/2+2,           134},       {width/2,     textboxheight}}},
  .WindKtsAveRect = {{{-2,                  134},       {width/2,     textboxheight}}},

  .DateRect =       {{{96,                  126},       {46,          textboxheight}}},
  .SunsetRect =     {{{22,                  126},       {width/2,     textboxheight}}},
  .CitiRect =       {{{0,                   height-11}, {width,       textboxheight-9}}},
  .BatteryRect =    {{{0,                   22},        {width/2,     textboxheight}}},
  .SunsetIconRect = {{{0,                   128+3},     {20,          textboxheight}}},
  .BTIconRect =     {{{0,                   128+3},     {20,          textboxheight}}},

  .Steps =          {{{width/2,                   22},        {width/2,               textboxheight}}}
};
#endif

static char* weather_conditions[] = {
  "\U0000F07B", // 'unknown': 0,
  "\U0000f00e", //thunderstorm with light rain: 1
  "\U0000f02c", //thunderstorm with light rain: 2
  "\U0000f010", //thunderstorm with rain: 3
  "\U0000f02d", //thunderstorm with rain: 4
  "\U0000f01e", //thunderstorm with heavy rain: 5
  "\U0000f01e", //thunderstorm with heavy rain: 6
  "\U0000f005", //light thunderstorm: 7
  "\U0000f025", //light thunderstorm: 8
  "\U0000f01e", //thunderstorm: 9
  "\U0000f01e", //thunderstorm: 10
  "\U0000f01e", //heavy thunderstorm: 11
  "\U0000f01e", //heavy thunderstorm: 12
  "\U0000f01e", //ragged thunderstorm: 13
  "\U0000f01e", //ragged thunderstorm: 14
  "\U0000f00e", //thunderstorm with light drizzle: 15
  "\U0000f02c", //thunderstorm with light drizzle: 16
  "\U0000f00e", //thunderstorm with drizzle: 17
  "\U0000f02c", //thunderstorm with drizzle: 18
  "\U0000f01d", //thunderstorm with heavy drizzle: 19
  "\U0000f01d", //thunderstorm with heavy drizzle: 20
  "\U0000f00b", //light intensity drizzle: 21
  "\U0000f02b", //light intensity drizzle: 22
  "\U0000f01c", //drizzle: 23
  "\U0000f01c", //drizzle: 24
  "\U0000f01a", //heavy intensity drizzle: 25
  "\U0000f01a", //heavy intensity drizzle: 26
  "\U0000f00b", //light intensity drizzle rain: 27
  "\U0000f02b", //light intensity drizzle rain: 28
  "\U0000f00b", //drizzle rain: 29
  "\U0000f029", //drizzle rain: 30
  "\U0000f019", //heavy intensity drizzle rain: 31
  "\U0000f019", //heavy intensity drizzle rain: 32
  "\U0000f01a", //shower rain and drizzle: 33
  "\U0000f01a", //shower rain and drizzle: 34
  "\U0000f01a", //heavy shower rain and drizzle: 35
  "\U0000f01a", //heavy shower rain and drizzle: 36
  "\U0000f00b", //shower drizzle: 37
  "\U0000f02b", //shower drizzle: 38
  "\U0000f01a", //light rain: 39
  "\U0000f01a", //light rain: 40
  "\U0000f019", //moderate rain: 41
  "\U0000f019", //moderate rain: 42
  "\U0000f019", //heavy intensity rain: 43
  "\U0000f019", //heavy intensity rain: 44
  "\U0000f019", //very heavy rain: 45
  "\U0000f019", //very heavy rain: 46
  "\U0000f018", //extreme rain: 47
  "\U0000f018", //extreme rain: 48
  "\U0000f017", //freezing rain: 49
  "\U0000f017", //freezing rain: 50
  "\U0000f01a", //light intensity shower rain: 51
  "\U0000f01a", //light intensity shower rain: 52
  "\U0000f01a", //shower rain: 53
  "\U0000f01a", //shower rain: 54
  "\U0000f01a", //heavy intensity shower rain: 55
  "\U0000f01a", //heavy intensity shower rain: 56
  "\U0000f018", //ragged shower rain: 57
  "\U0000f018", //ragged shower rain: 58
  "\U0000f00a", //light snow: 59
  "\U0000f02a", //light snow: 60
  "\U0000f01b", //Snow: 61
  "\U0000f01b", //Snow: 62
  "\U0000f076", //Heavy snow: 63
  "\U0000f076", //Heavy snow: 64
  "\U0000f017", //Sleet: 65
  "\U0000f017", //Sleet: 66
  "\U0000f0b2", //Light shower sleet: 67
  "\U0000f0b4", //Light shower sleet: 68
  "\U0000f0b5", //Shower sleet: 69
  "\U0000f0b5", //Shower sleet: 70
  "\U0000f006", //Light rain and snow: 71
  "\U0000f026", //Light rain and snow: 72
  "\U0000f017", //Rain and snow: 73
  "\U0000f017", //Rain and snow: 74
  "\U0000f00a", //Light shower snow: 75
  "\U0000f02a", //Light shower snow: 76
  "\U0000f00a", //Shower snow: 77
  "\U0000f02a", //Shower snow: 78
  "\U0000f076", //Heavy shower snow: 79
  "\U0000f076", //Heavy shower snow: 80
  "\U0000f003", //mist: 81
  "\U0000f04a", //mist: 82
  "\U0000f062", //Smoke: 83
  "\U0000f062", //Smoke: 84
  "\U0000f0b6", //Haze: 85
  "\U0000f023", //Haze: 86
  "\U0000f082", //sand/ dust whirls: 87
  "\U0000f082", //sand/ dust whirls: 88
  "\U0000f014", //fog: 89
  "\U0000f014", //fog: 90
  "\U0000f082", //sand: 91
  "\U0000f082", //sand: 92
  "\U0000f082", //dust: 93
  "\U0000f082", //dust: 94
  "\U0000f0c8", //volcanic ash: 95
  "\U0000f0c8", //volcanic ash: 96
  "\U0000f011", //squalls: 97
  "\U0000f011", //squalls: 98
  "\U0000f056", //tornado: 99
  "\U0000f056", //tornado: 100
  "\U0000f00d", //clear sky: 101
  "\U0000f02e", //clear sky: 102
  "\U0000f00c", //few clouds: 11-25%: 103
  "\U0000f081", //few clouds: 11-25%: 104
  "\U0000f002", //scattered clouds: 25-50%: 105
  "\U0000f086", //scattered clouds: 25-50%: 106
  "\U0000f041", //broken clouds: 51-84%: 107
  "\U0000f041", //broken clouds: 51-84%: 108
  "\U0000f013", //overcast clouds: 85-100%: 109
  "\U0000f013", //overcast clouds: 85-100%: 110
  "\U0000f056", //tornado: 111
  "\U0000f01d", //storm-showers: 112
  "\U0000f073", //hurricane: 113
  "\U0000f076", //snowflake-cold: 114
  "\U0000f072", //hot: 115
  "\U0000f050", //windy: 116
  "\U0000f015", //hail: 117
  "\U0000f050", //strong-wind: 118
};

static char* forecast_conditions[] = {
  "\U0000F07B", // 'unknown': 0,
  "\U0000f00e", //thunderstorm with light rain: 1
  "\U0000f02c", //thunderstorm with light rain: 2
  "\U0000f010", //thunderstorm with rain: 3
  "\U0000f02d", //thunderstorm with rain: 4
  "\U0000f01e", //thunderstorm with heavy rain: 5
  "\U0000f01e", //thunderstorm with heavy rain: 6
  "\U0000f005", //light thunderstorm: 7
  "\U0000f025", //light thunderstorm: 8
  "\U0000f01e", //thunderstorm: 9
  "\U0000f01e", //thunderstorm: 10
  "\U0000f01e", //heavy thunderstorm: 11
  "\U0000f01e", //heavy thunderstorm: 12
  "\U0000f01e", //ragged thunderstorm: 13
  "\U0000f01e", //ragged thunderstorm: 14
  "\U0000f00e", //thunderstorm with light drizzle: 15
  "\U0000f02c", //thunderstorm with light drizzle: 16
  "\U0000f00e", //thunderstorm with drizzle: 17
  "\U0000f02c", //thunderstorm with drizzle: 18
  "\U0000f01d", //thunderstorm with heavy drizzle: 19
  "\U0000f01d", //thunderstorm with heavy drizzle: 20
  "\U0000f00b", //light intensity drizzle: 21
  "\U0000f02b", //light intensity drizzle: 22
  "\U0000f01c", //drizzle: 23
  "\U0000f01c", //drizzle: 24
  "\U0000f01a", //heavy intensity drizzle: 25
  "\U0000f01a", //heavy intensity drizzle: 26
  "\U0000f00b", //light intensity drizzle rain: 27
  "\U0000f02b", //light intensity drizzle rain: 28
  "\U0000f00b", //drizzle rain: 29
  "\U0000f029", //drizzle rain: 30
  "\U0000f019", //heavy intensity drizzle rain: 31
  "\U0000f019", //heavy intensity drizzle rain: 32
  "\U0000f01a", //shower rain and drizzle: 33
  "\U0000f01a", //shower rain and drizzle: 34
  "\U0000f01a", //heavy shower rain and drizzle: 35
  "\U0000f01a", //heavy shower rain and drizzle: 36
  "\U0000f00b", //shower drizzle: 37
  "\U0000f02b", //shower drizzle: 38
  "\U0000f01a", //light rain: 39
  "\U0000f01a", //light rain: 40
  "\U0000f019", //moderate rain: 41
  "\U0000f019", //moderate rain: 42
  "\U0000f019", //heavy intensity rain: 43
  "\U0000f019", //heavy intensity rain: 44
  "\U0000f019", //very heavy rain: 45
  "\U0000f019", //very heavy rain: 46
  "\U0000f018", //extreme rain: 47
  "\U0000f018", //extreme rain: 48
  "\U0000f017", //freezing rain: 49
  "\U0000f017", //freezing rain: 50
  "\U0000f01a", //light intensity shower rain: 51
  "\U0000f01a", //light intensity shower rain: 52
  "\U0000f01a", //shower rain: 53
  "\U0000f01a", //shower rain: 54
  "\U0000f01a", //heavy intensity shower rain: 55
  "\U0000f01a", //heavy intensity shower rain: 56
  "\U0000f018", //ragged shower rain: 57
  "\U0000f018", //ragged shower rain: 58
  "\U0000f00a", //light snow: 59
  "\U0000f02a", //light snow: 60
  "\U0000f01b", //Snow: 61
  "\U0000f01b", //Snow: 62
  "\U0000f076", //Heavy snow: 63
  "\U0000f076", //Heavy snow: 64
  "\U0000f017", //Sleet: 65
  "\U0000f017", //Sleet: 66
  "\U0000f0b2", //Light shower sleet: 67
  "\U0000f0b4", //Light shower sleet: 68
  "\U0000f0b5", //Shower sleet: 69
  "\U0000f0b5", //Shower sleet: 70
  "\U0000f006", //Light rain and snow: 71
  "\U0000f026", //Light rain and snow: 72
  "\U0000f017", //Rain and snow: 73
  "\U0000f017", //Rain and snow: 74
  "\U0000f00a", //Light shower snow: 75
  "\U0000f02a", //Light shower snow: 76
  "\U0000f00a", //Shower snow: 77
  "\U0000f02a", //Shower snow: 78
  "\U0000f076", //Heavy shower snow: 79
  "\U0000f076", //Heavy shower snow: 80
  "\U0000f003", //mist: 81
  "\U0000f04a", //mist: 82
  "\U0000f062", //Smoke: 83
  "\U0000f062", //Smoke: 84
  "\U0000f0b6", //Haze: 85
  "\U0000f023", //Haze: 86
  "\U0000f082", //sand/ dust whirls: 87
  "\U0000f082", //sand/ dust whirls: 88
  "\U0000f014", //fog: 89
  "\U0000f014", //fog: 90
  "\U0000f082", //sand: 91
  "\U0000f082", //sand: 92
  "\U0000f082", //dust: 93
  "\U0000f082", //dust: 94
  "\U0000f0c8", //volcanic ash: 95
  "\U0000f0c8", //volcanic ash: 96
  "\U0000f011", //squalls: 97
  "\U0000f011", //squalls: 98
  "\U0000f056", //tornado: 99
  "\U0000f056", //tornado: 100
  "\U0000f00d", //clear sky: 101
  "\U0000f02e", //clear sky: 102
  "\U0000f00c", //few clouds: 11-25%: 103
  "\U0000f081", //few clouds: 11-25%: 104
  "\U0000f002", //scattered clouds: 25-50%: 105
  "\U0000f086", //scattered clouds: 25-50%: 106
  "\U0000f041", //broken clouds: 51-84%: 107
  "\U0000f041", //broken clouds: 51-84%: 108
  "\U0000f013", //overcast clouds: 85-100%: 109
  "\U0000f013", //overcast clouds: 85-100%: 110
  "\U0000f056", //tornado: 111
  "\U0000f01d", //storm-showers: 112
  "\U0000f073", //hurricane: 113
  "\U0000f076", //snowflake-cold: 114
  "\U0000f072", //hot: 115
  "\U0000f050", //windy: 116
  "\U0000f015", //hail: 117
  "\U0000f050", //strong-wind: 118
};

static char* wind_direction[] = {
    "\U0000F044",//'North': 0,
    "\U0000F043", //'NNE': 1,
     "\U0000F043",//'NE': 2,
     "\U0000F043",//'ENE': 3,
     "\U0000F048",//'East': 4,
     "\U0000F087",//'ESE': 5,
     "\U0000F087",//'SE': 6,
     "\U0000F087",//'SSE': 7,
     "\U0000F058",//'South': 8,
     "\U0000F057",//'SSW': 9,
     "\U0000F057",//'SW': 10,
     "\U0000F057",//'WSW': 11,
     "\U0000F04D",//'West': 12,
     "\U0000F088",//'WNW': 13,
     "\U0000F088",//'NW': 14,
     "\U0000F088",//'NNW': 15,
     "\U0000F04B", //'Variable': 16
};
//////Init Configuration///
//Init Clay
ClaySettings settings;
// Initialize the default settings

int HourSunrise=700;
int HourSunset=2200;
bool BTOn=true;
//bool GPSOn=true;
bool IsNightNow=false;

//////End Configuration///
///////////////////////////

static GColor ColorSelect(GColor ColorDay, GColor ColorNight){
  if (settings.NightTheme && IsNightNow ){
    return ColorNight;
  } 
  else{
    return ColorDay;
  }
}


// Callback for js request
void request_watchjs(){
  //Starting loop at 0
  s_loop = 0;
  // Begin dictionary
  DictionaryIterator * iter;
  app_message_outbox_begin( & iter);
  // Add a key-value pair
  dict_write_uint8(iter, 0, 0);
  // Send the message!
  app_message_outbox_send();
}

///BT Connection
static void bluetooth_callback(bool connected){
  BTOn = connected;
}

static void bluetooth_vibe_icon (bool connected) {

  layer_set_hidden(s_canvas_bt_icon, connected);
  layer_set_hidden(s_canvas_sunset_icon, !connected);

  if(!connected && !quiet_time_is_active()) {
    // Issue a vibrating alert
    vibes_double_pulse();
  }
}

static void update_rotation_effect(void){
  effect_layer_destroy(effect_layer_2);
  GRect rotation_bounds = layer_get_bounds(window_get_root_layer(s_window));
  effect_layer_2 = effect_layer_create(rotation_bounds);
  effect_layer_add_effect(effect_layer_2, effect_rotate_90_degrees, (void *)settings.Rotation);
  layer_add_child(window_get_root_layer(s_window), effect_layer_get_layer(effect_layer_2));
}

static void onreconnection(bool before, bool now){
  if (!before && now){
    APP_LOG(APP_LOG_LEVEL_DEBUG, "BT reconnected, requesting update at %d", s_minutes);
    request_watchjs();
  }
}


//Add in HEALTH to the watchface
static char s_current_steps_buffer[32];
static int s_step_count = 0, s_step_goal = 0, s_step_average = 0;

// Is step data available?
bool step_data_is_available() {

  return HealthServiceAccessibilityMaskAvailable &
    health_service_metric_accessible(HealthMetricStepCount,
      time_start_of_today(), time(NULL));
}

// Daily step goal
static void get_step_goal() {
  if(settings.HealthOff){
    return;
  }
  else{
  const time_t start = time_start_of_today();
  const time_t end = start + SECONDS_PER_DAY;
  s_step_goal = (int)health_service_sum_averaged(HealthMetricStepCount,
    start, end, HealthServiceTimeScopeDaily);
  }
}

// Todays current step count
static void get_step_count() {
   if(settings.HealthOff){
    return;
  } 
  else{
  //if(tick_time->tm_min%30==0) {
    s_step_count = (int)health_service_sum_today(HealthMetricStepCount);
  }
  }
//}
// Average daily step count for this time of day
static void get_step_average() {
  if(settings.HealthOff){
    return;
  } 
  else{
  const time_t start = time_start_of_today();
  const time_t end = time(NULL);
  s_step_average = (int)health_service_sum_averaged(HealthMetricStepCount,
    start, end, HealthServiceTimeScopeDaily);
  }
}

static void display_step_count() {
  if(settings.HealthOff){
    return;
  }
  else{
  int thousands = s_step_count / 1000;
  int hundreds = s_step_count % 1000;
  static char s_emoji[5];

  if(s_step_count >= s_step_average) {
    text_layer_set_text_color(s_step_layer, PBL_IF_BW_ELSE(ColorSelect(settings.Text1Color, settings.Text1ColorN), ColorSelect(settings.Text3Color, settings.Text3ColorN)));
    snprintf(s_emoji, sizeof(s_emoji), "\U0001F600");
  } else {
    text_layer_set_text_color(s_step_layer, PBL_IF_BW_ELSE(ColorSelect(settings.Text1Color, settings.Text1ColorN), ColorSelect(settings.Text3Color, settings.Text3ColorN)));
    snprintf(s_emoji, sizeof(s_emoji), "\U0001F61E");
  }

  if(thousands > 0) {
    snprintf(s_current_steps_buffer, sizeof(s_current_steps_buffer),
      "%d,%03d %s", thousands, hundreds, s_emoji);
  } else {
    snprintf(s_current_steps_buffer, sizeof(s_current_steps_buffer),
      "%d %s", hundreds, s_emoji);
  }
  text_layer_set_text(s_step_layer, s_current_steps_buffer);
 //  text_layer_set_text(s_step_layer, "15,000");
}
}



static void health_handler(HealthEventType event, void *context) {
  if(!settings.HealthOff && (event == HealthEventSignificantUpdate)) {
    get_step_goal();
  }

  if(!settings.HealthOff && (event != HealthEventSleepUpdate)) {
    get_step_count();
    get_step_average();
    display_step_count();

  }
}

void update_hour_area_layer(Layer *l, GContext* ctx7) {
  // check layer bounds
 // GRect bounds = layer_get_unobstructed_bounds(l);
  GRect bounds = layer_get_bounds(l);

//   #ifdef PBL_ROUND
//  //   bounds = GRect(0, ROUND_VERTICAL_PADDING, bounds.size.w, bounds.size.h - ROUND_VERTICAL_PADDING * 2);
//     // bounds = GRect(0, 0, 76, 180);
//      bounds = GRect(0,0, (bounds.size.w/2)-14, bounds.size.h);
//   #else
//      //bounds = GRect(0,0,58,168);
//      bounds = GRect(0,0,(bounds.size.w/2)-14, bounds.size.h);
//   #endif

  // initialize FCTX, the fancy 3rd party drawing library that all the cool kids use
  FContext fctx;

  fctx_init_context(&fctx, ctx7);
  fctx_set_color_bias(&fctx, 0);
  fctx_set_fill_color(&fctx, ColorSelect(settings.HourColor, settings.HourColorN));


  // calculate font size
 // int font_size = 4 * bounds.size.h / 7;
  int font_size = bounds.size.h/1.85;

  // steelfish metrics
//  int v_padding = bounds.size.h / 16;
//  int h_padding = bounds.size.w / 16;
  int h_adjust = 0;
  int v_adjust = 0;


    #ifdef PBL_COLOR
      fctx_enable_aa(true);
    #endif
  

  // if it's a round watch, EVERYTHING CHANGES
  #ifdef PBL_ROUND
//    v_adjust = ROUND_VERTICAL_PADDING;
    v_adjust = 0;

  #else
    // for rectangular watches, adjust X position based on sidebar position
  //    h_adjust -= ACTION_BAR_WIDTH / 2 + 1;
   h_adjust = 0;
  #endif

  FPoint time_pos;
  fctx_begin_fill(&fctx);
  fctx_set_text_em_height(&fctx, time_font, font_size);

  //int hourdraw;
  
  time_t temp = time(NULL);
  struct tm *time_now = localtime(&temp);

  char hourdraw[8];
//   if (clock_is_24h_style()){
//     hourdraw=s_hours;
//     snprintf(hournow,sizeof(hournow),"%02d",hourdraw);
//     }
//   else {
//     if (s_hours==0 || s_hours==12){
//       hourdraw=12;
//     }
//     else hourdraw=s_hours%12;    
//   snprintf(hournow, sizeof(hournow), "%d", hourdraw);
//  // hourdraw = hourdraw1+(('0'==hourdraw1[0])?1:0));
//   }

  if(clock_is_24h_style() && settings.RemoveZero24h){
      strftime(hourdraw, sizeof(hourdraw),"%k",time_now);
  } else if (clock_is_24h_style() && !settings.RemoveZero24h) {
      strftime(hourdraw, sizeof(hourdraw),"%H",time_now);
  } else if (settings.AddZero12h) {
    strftime(hourdraw, sizeof(hourdraw),"%I",time_now);
  } else {
    strftime(hourdraw, sizeof(hourdraw),"%l",time_now);
  }
  
 
  // draw hours

  time_pos.x = INT_TO_FIXED((bounds.size.w/2)-config.hour_x_adjust + h_adjust);
  time_pos.y = INT_TO_FIXED((bounds.size.h / 2)-config.hour_y_adjust + v_adjust);
//  fctx_set_pivot(&fctx, time_pos);
  fctx_set_offset(&fctx, time_pos);
  fctx_draw_string(&fctx, hourdraw, time_font, GTextAlignmentRight, FTextAnchorMiddle);
  fctx_end_fill(&fctx);

  fctx_deinit_context(&fctx);
}

void update_minute_area_layer(Layer *a, GContext* ctx8) {
  // check layer bounds
 GRect bounds = layer_get_bounds(a);

  FContext fctx1;

  fctx_init_context(&fctx1, ctx8);
  fctx_set_color_bias(&fctx1, 0);
  fctx_set_fill_color(&fctx1, ColorSelect(settings.MinColor, settings.MinColorN));


  // calculate font size
 // int font_size = 4 * bounds.size.h / 7;
  int font_size2 = bounds.size.h/1.85;

  //font metrics
//  int v_padding2 = bounds.size.h / 16;
  int h_adjust2 = 0;
  int v_adjust2 = 0;


    #ifdef PBL_COLOR
      fctx_enable_aa(true);
    #endif
  

  // if it's a round watch, EVERYTHING CHANGES
  #ifdef PBL_ROUND
 //   v_adjust2 = ROUND_VERTICAL_PADDING;
     v_adjust2 = 0;

  #else
    // for rectangular watches, adjust X position based on sidebar position
 //     h_adjust2 -= ACTION_BAR_WIDTH / 2 + 1;
     h_adjust2 = 0;
  #endif

  FPoint time_pos2;
  fctx_begin_fill(&fctx1);
  fctx_set_text_em_height(&fctx1, time_font, font_size2);
//  fctx_set_text_em_height(&fctx, minutes_font, font_size);

  // int mindraw;
  // mindraw = s_minutes;
  // char minnow[8];
  // snprintf(minnow, sizeof(minnow), "%02d", mindraw);

  time_t temp = time(NULL);
  struct tm *time_now = localtime(&temp);
  
  char mindraw[8];

  strftime(mindraw, sizeof(mindraw), "%M", time_now);
  
  //draw minutes
 // time_pos2.x = INT_TO_FIXED(bounds.size.w / 2 + h_adjust2);
  //time_pos2.y = INT_TO_FIXED(bounds.size.h - v_padding2 + v_adjust2);
  //time_pos2.x = INT_TO_FIXED(PBL_IF_ROUND_ELSE(104,86) + h_adjust2);
  time_pos2.x = INT_TO_FIXED((bounds.size.w/2)+config.min_x_adjust + h_adjust2);
  time_pos2.y = INT_TO_FIXED((bounds.size.h / 2)+config.min_y_adjust + v_adjust2);
  fctx_set_offset(&fctx1, time_pos2);
//  fctx_draw_string(&fctx1, minnow, time_font, GTextAlignmentCenter, FTextAnchorBaseline);
  fctx_draw_string(&fctx1, mindraw, time_font, GTextAlignmentLeft, FTextAnchorMiddle);
  fctx_end_fill(&fctx1);

  fctx_deinit_context(&fctx1);
}

//Update main layer

static void layer_update_proc_pre_rotate(Layer * layer1, GContext * ctx1){
  // Create Rects
  GRect bounds = layer_get_bounds(layer1);

  GRect MediumBand = config.MediumBand[0];
  GRect WindKtsNowRect = config.WindKtsNowRect[0];
  GRect WindDirNowRect = config.WindDirNowRect[0];
  GRect TempRect = config.TempRect[0];
  GRect IconNowRect = config.IconNowRect[0];
  GRect CondRect = config.CondRect[0];
  GRect IconForeRect = config.IconForeRect[0];
  GRect TempLowRect = config.TempLowRect[0];
  GRect WindDirAveRect = config.WindDirAveRect[0];
  GRect WindKtsAveRect = config.WindKtsAveRect[0];
  
//   GRect MediumBand =
//     PBL_IF_ROUND_ELSE(
//      GRect(0,0,(bounds1.size.w), bounds1.size.h),
//       GRect(0, 0, (bounds1.size.w), bounds1.size.h));
  
//  GRect WindKtsNowRect =  
//     (PBL_IF_ROUND_ELSE(
//    (GRect(bounds1.size.w/2-15,2,30,20)),
//       (GRect(-2,12,bounds1.size.w/2,20))));
 
//   GRect WindDirNowRect =  
//     (PBL_IF_ROUND_ELSE(
//    (GRect(bounds1.size.w/2-15,20,30,20)),
//       (GRect(bounds1.size.w/2+2,12,bounds1.size.w/2,20))));
  
//   GRect TempRect =  
//     (PBL_IF_ROUND_ELSE(
//    (GRect(bounds1.size.w/2-15,34,30,20)),
//       (GRect(bounds1.size.w/2-15,28,30,20))));
  
//   GRect IconNowRect =
//     (PBL_IF_ROUND_ELSE(
//        GRect(bounds1.size.w/2-20, 56,40,40),
//           GRect(30,20, 40,40)));
  
//     GRect CondRect =  
//     (PBL_IF_ROUND_ELSE(
//       (GRect(bounds1.size.w/2-15,78,30,20)),
//       (GRect(bounds1.size.w/2-15,72,30,20))));

  
//    GRect IconForeRect =
//     (PBL_IF_ROUND_ELSE(
//     GRect (bounds1.size.w/2-20, 100,40,40),
//     GRect(bounds1.size.w/2-20, 94, 40,40)));
  
//   GRect TempLowRect =
//     (PBL_IF_ROUND_ELSE(
//   (GRect(bounds1.size.w/2-15,122,30,20)),
//     (GRect(bounds1.size.w/2-15,116,30,20))));
  
  
//   GRect WindDirAveRect =  
//     (PBL_IF_ROUND_ELSE(
//    (GRect(bounds1.size.w/2-15,142,30,20)),
//       (GRect(bounds1.size.w/2+2,134,bounds1.size.w/2,20))));
 
//   GRect WindKtsAveRect =  
//     (PBL_IF_ROUND_ELSE(
//    (GRect(bounds1.size.w/2-15,158,30,20)),
//       (GRect(-2,134,bounds1.size.w/2,20))));
  

  
  //onreconnection(BTOn, connection_service_peek_pebble_app_connection());
 // bluetooth_callback(connection_service_peek_pebble_app_connection());
  
  char TempToDraw[44];
  char CondToDraw[44];
  char TempLowToDraw[44];
    char IconNowToDraw[20];
  char IconForeToDraw[20];
  
    char WindDirNowToDraw[20];
    char WindKtsNowToDraw[44];
    char WindDirAveToDraw[20];
    char WindKtsAveToDraw[44];


  /*if (!BTOn){
    snprintf(TempToDraw, sizeof(TempToDraw), " ");
  //  snprintf(WindToDraw, sizeof(WindToDraw), " ");
    snprintf(CondToDraw, sizeof(CondToDraw), " ");
  }
  else if (!GPSOn){
    snprintf(TempToDraw, sizeof(TempToDraw), " ");
   // snprintf(WindToDraw, sizeof(WindToDraw), " ");
    snprintf(CondToDraw, sizeof(CondToDraw), " ");    
  }
  else {*/
    snprintf(TempToDraw, sizeof(TempToDraw), "%s",tempstring);
    snprintf(CondToDraw, sizeof(CondToDraw), "%s",temphistring); 
    snprintf(TempLowToDraw,sizeof(TempLowToDraw),"%s",templowstring);
    snprintf(IconNowToDraw, sizeof(IconNowToDraw),"%s",iconnowstring);
    snprintf(IconForeToDraw,sizeof(IconForeToDraw),"%s",iconforestring);
  
     snprintf(WindDirNowToDraw,sizeof(WindDirNowToDraw),"%s",windiconnowstring);
     snprintf(WindKtsNowToDraw,sizeof(WindKtsNowToDraw),"%s",windstring);
     snprintf(WindDirAveToDraw,sizeof(WindDirAveToDraw),"%s",windiconavestring);
     snprintf(WindKtsAveToDraw,sizeof(WindKtsAveToDraw),"%s",windavestring);

  // }
  //Build display
  graphics_context_set_fill_color(ctx1, ColorSelect(settings.Back1Color, settings.Back1ColorN));
  graphics_fill_rect(ctx1, bounds, 0, GCornerNone);
  graphics_context_set_fill_color(ctx1, ColorSelect(settings.Back1Color, settings.Back1ColorN));
  graphics_fill_rect(ctx1, MediumBand,0,GCornerNone);
  

  if(settings.UseWeather){
  graphics_context_set_text_color(ctx1, ColorSelect(settings.Text1Color, settings.Text1ColorN));
  graphics_draw_text(ctx1, TempToDraw, FontWeather, TempRect, GTextOverflowModeFill, GTextAlignmentCenter, NULL);
  graphics_draw_text(ctx1, CondToDraw, FontWeather, CondRect, GTextOverflowModeFill, GTextAlignmentCenter, NULL);
  graphics_draw_text(ctx1, TempLowToDraw, FontWeather, TempLowRect, GTextOverflowModeFill, GTextAlignmentCenter, NULL);
  graphics_draw_text (ctx1, IconNowToDraw,FontWeatherIcons,IconNowRect,GTextOverflowModeFill,GTextAlignmentCenter,NULL);
  graphics_draw_text(ctx1, IconForeToDraw,FontWeatherIcons,IconForeRect,GTextOverflowModeFill,GTextAlignmentCenter, NULL);
  
  graphics_context_set_text_color(ctx1, ColorSelect(settings.Text5Color, settings.Text5ColorN));
  graphics_draw_text(ctx1, WindDirNowToDraw,FontWeatherIcons,WindDirNowRect,GTextOverflowModeFill,PBL_IF_ROUND_ELSE(GTextAlignmentCenter,GTextAlignmentLeft), NULL);
  graphics_draw_text(ctx1, WindKtsNowToDraw,FontWind,WindKtsNowRect,GTextOverflowModeFill,PBL_IF_ROUND_ELSE(GTextAlignmentCenter,GTextAlignmentRight), NULL);
  graphics_draw_text(ctx1, WindDirAveToDraw,FontWeatherIcons,WindDirAveRect,GTextOverflowModeFill,PBL_IF_ROUND_ELSE(GTextAlignmentCenter,GTextAlignmentLeft), NULL);
  graphics_draw_text(ctx1, WindKtsAveToDraw,FontWind,WindKtsAveRect,GTextOverflowModeFill,PBL_IF_ROUND_ELSE(GTextAlignmentCenter,GTextAlignmentRight), NULL);
  
  }
 
 
    
}



static void layer_update_proc(Layer * layer, GContext * ctx){
  // Create Rects
  //GRect bounds3 = layer_get_bounds(layer);

  GRect DateRect = config.DateRect[0];
  GRect SunsetRect = config.SunsetRect[0];
  GRect CitiRect = config.CitiRect[0];
  GRect BatteryRect = config.BatteryRect[0];
 
  //int offsetdate = PBL_IF_RECT_ELSE(12, 10);
//   GRect DateRect = 
//   //  (0, offsetdate, bounds3.size.w, bounds1.size.h/4);
//     (PBL_IF_ROUND_ELSE(
//       GRect((bounds3.size.w/2)+12, 122+10, 46, 20),
//       GRect(96, 126, 46, 20)));
  
//   GRect SunsetRect = 
//     (PBL_IF_ROUND_ELSE(
//       GRect(0+18,122+10,bounds3.size.w/2-10-22,20),
//       GRect(22, 126, bounds3.size.w/2,20)));
    
//  GRect CitiRect =
//     (PBL_IF_ROUND_ELSE(
//       GRect(18, 30/*142+8*/, bounds3.size.w/2-14-18,20),
//       GRect(0,168-11, bounds3.size.w, 11)));
  
//  GRect BatteryRect =
//    (PBL_IF_ROUND_ELSE(
// //    GRect(55+27+18,140, 40, 22),
//       GRect((bounds3.size.w/2)+12,142+8,bounds3.size.w,22),
//       GRect(0,22, bounds3.size.w/2, 20)));
  
  


   //Date
  // Local language
  const char * sys_locale = i18n_get_system_locale();
  char datenow[10];
  fetchwday(s_weekday, sys_locale, datenow);
  char convertday[4];
  snprintf(convertday, sizeof(convertday), " %02d", s_day);
  // Concatenate date
  strcat(datenow, convertday);
  //Battery
  int battery_level = battery_state_service_peek().charge_percent;
  char battperc[20];
  snprintf(battperc, sizeof(battperc), "%d", battery_level);
  strcat(battperc, "%");
  // Draw AM PM 24H
  /*char ampm[5];
  if (clock_is_24h_style()){
    snprintf(ampm, sizeof(ampm), "24H");
  }
  else if (s_hours<12){
    snprintf(ampm, sizeof(ampm), "AM");    
  }
  else {
    snprintf(ampm, sizeof(ampm), "PM"); 
  }*/
  //Connection settings
  // Prepare to draw
  // Update connection toggle
  //onreconnection(BTOn, connection_service_peek_pebble_app_connection());
 // bluetooth_callback(connection_service_peek_pebble_app_connection());
  
  
 char LocToDraw[44];
  char SunsetToDraw[44];
int nowthehouris = s_hours * 100 + s_minutes;
  /*if (!BTOn){
    snprintf(LocToDraw, sizeof(LocToDraw), " ");
    snprintf(SunsetToDraw, sizeof(SunsetToDraw),  "%s", " ");
  }
  else if (!GPSOn){
 
    snprintf(LocToDraw, sizeof(LocToDraw), " ");
    snprintf(SunsetToDraw, sizeof(SunsetToDraw),  "%s", " ");    
  }
  else {*/
    snprintf(LocToDraw, sizeof(LocToDraw), "%s",citistring);
 
  
  if (HourSunrise <= nowthehouris && nowthehouris <= HourSunset){
     if (clock_is_24h_style()){
         snprintf(SunsetToDraw, sizeof(SunsetToDraw), "%s",sunsetstring); 
     }
     else {
        snprintf(SunsetToDraw, sizeof(SunsetToDraw), "%s",sunsetstring12); 
     }
    } 
    else {
      if (clock_is_24h_style()){

      snprintf(SunsetToDraw, sizeof(SunsetToDraw), "%s",sunrisestring);
    }
    
      else {snprintf(SunsetToDraw, sizeof(SunsetToDraw), "%s",sunrisestring12); 
     }
    }
  //}
  

 
  //dates band
  graphics_context_set_text_color(ctx, ColorSelect(settings.Text2Color, settings.Text2ColorN));
  graphics_draw_text(ctx, SunsetToDraw, FontDate, SunsetRect, GTextOverflowModeFill, PBL_IF_ROUND_ELSE(GTextAlignmentRight,GTextAlignmentLeft), NULL); 
  

  if(settings.UseWeather){
  graphics_context_set_text_color(ctx,ColorSelect(settings.Text4Color,settings.Text4ColorN));
  graphics_draw_text(ctx, LocToDraw, FontCity, CitiRect, GTextOverflowModeTrailingEllipsis, PBL_IF_ROUND_ELSE(GTextAlignmentRight,GTextAlignmentCenter), NULL); 
  }
 
  graphics_context_set_text_color(ctx, ColorSelect(settings.Text3Color, settings.Text3ColorN));
  graphics_draw_text(ctx, datenow, FontDate, DateRect, GTextOverflowModeTrailingEllipsis, PBL_IF_ROUND_ELSE(GTextAlignmentLeft,GTextAlignmentRight), NULL);
  graphics_draw_text(ctx, battperc, FontDate, BatteryRect, GTextOverflowModeWordWrap, PBL_IF_ROUND_ELSE(GTextAlignmentLeft, GTextAlignmentLeft), NULL);
   
}
  

static void layer_update_proc_sunset(Layer * layer2, GContext * ctx2){
   // Create Rects

  GRect SunsetIconRect = config.SunsetIconRect[0];

  // GRect SunsetIconRect = 
  //   (PBL_IF_ROUND_ELSE(
  //     GRect(24,126+10,20,20),
  //     GRect(0,128+3,20,20)));
 
 //onreconnection(BTOn, connection_service_peek_pebble_app_connection());
// bluetooth_callback(connection_service_peek_pebble_app_connection());
  
  char SunsetIconToDraw[20];
  char SunsetIconToShow[20];
  int nowthehouris = s_hours * 100 + s_minutes;
   if (HourSunrise <= nowthehouris && nowthehouris <= HourSunset){
      snprintf(SunsetIconToShow, sizeof(SunsetIconToShow),  "%s", "\U0000F052");
  } 
  else{
      snprintf(SunsetIconToShow, sizeof(SunsetIconToShow),  "%s",  "\U0000F051");
  }
  
 
  
  /*if (!BTOn){
       snprintf(SunsetIconToDraw, sizeof(SunsetIconToDraw),  "%s"," ");
  }
  else if (!GPSOn){
    snprintf(SunsetIconToDraw, sizeof(SunsetIconToDraw),  "%s", " ");    
  }
  else*/ if (strcmp(citistring, " ") == 0){
    snprintf(SunsetIconToDraw, sizeof(SunsetIconToDraw),  "%s", " ");    
  }
  else {
    snprintf(SunsetIconToDraw, sizeof(SunsetIconToDraw), "%s",SunsetIconToShow/*"\U0000F052"*/); 
  }

 graphics_context_set_text_color(ctx2, ColorSelect(settings.Text2Color, settings.Text2ColorN));
 graphics_draw_text(ctx2, SunsetIconToDraw, FontIcon, SunsetIconRect, GTextOverflowModeFill,GTextAlignmentCenter, NULL);
 
}

static void layer_update_proc_bt(Layer * layer3, GContext * ctx3){
   // Create Rects
//  GRect bounds = layer_get_bounds(layer2);
 
  GRect BTIconRect = config.BTIconRect[0];
  // GRect BTIconRect = 
  //   (PBL_IF_ROUND_ELSE(
  //     GRect(24,126+10,20,20),
  //     GRect(0,128+3,20,20)));
  
 onreconnection(BTOn, connection_service_peek_pebble_app_connection());
 bluetooth_callback(connection_service_peek_pebble_app_connection());
  
 graphics_context_set_text_color(ctx3, ColorSelect(settings.Text3Color, settings.Text3ColorN));
 graphics_draw_text(ctx3, "z", FontIcon2, BTIconRect, GTextOverflowModeFill,GTextAlignmentCenter, NULL);
  

}

/////////////////////////////////////////
////Init: Handle Settings and Weather////
/////////////////////////////////////////
// Read settings from persistent storage
// Save the settings to persistent storage
static void prv_save_settings(){
  persist_write_data(SETTINGS_KEY, & settings, sizeof(settings));
}

static void prv_default_settings(){
  settings.Back1Color = GColorBlack;
  settings.Text1Color = GColorWhite;
  settings.Text2Color = GColorWhite;
  settings.Text3Color = GColorWhite;
  settings.Text4Color = GColorWhite;
  settings.Text5Color = GColorWhite;
  settings.HourColor = GColorWhite;
  settings.MinColor = GColorWhite;
  settings.HourColorN = GColorBlack;
  settings.MinColorN = GColorBlack;
  settings.Back1ColorN = GColorWhite;
  settings.Text1ColorN = GColorBlack;
  settings.Text2ColorN = GColorBlack;
  settings.Text3ColorN = GColorBlack; 
  settings.Text4ColorN = GColorBlack;
  settings.Text5ColorN = GColorBlack;
  settings.WeatherUnit = 0;
  settings.WindUnit = "kts";
  settings.UpSlider = 30;
  settings.NightTheme = true;
  settings.Rotation = true;  //true = clockwise 90, false = anti-clockwise 90 (aka "270")
  settings.HealthOff = false;
  settings.AddZero12h = false;
  settings.RemoveZero24h = false;
  settings.UseWeather = true;
}

static void prv_load_settings(){
  // Load the default settings
  prv_default_settings();
  // Read settings from persistent storage, if they exist
  persist_read_data(SETTINGS_KEY, & settings, sizeof(settings));
}

// Handle the response from AppMessage
static void prv_inbox_received_handler(DictionaryIterator * iter, void * context){
  s_loop = s_loop + 1;
  if (s_loop == 1){
    //Clean vars
  //  strcpy(tempstring, "");
  //  strcpy(condstring, "");
    strcpy(citistring, " ");
  //  strcpy(windstring, "");
 //   strcpy(sunsetstring, " ");
  //  strcpy(iconnowstring, "");
  //  strcpy(iconforestring, "");
 //   strcpy(tempforestring, "");
    
  }

  Tuple *healthoff_t = dict_find(iter, MESSAGE_KEY_HealthOff);
  if (healthoff_t) {
      if (healthoff_t -> value -> int32 == 0){
      settings.HealthOff = false;
      APP_LOG(APP_LOG_LEVEL_DEBUG, "Health on");
      health_service_events_unsubscribe();              // avoid double-subscribing
      health_service_events_subscribe(health_handler, NULL);  // ← ADD THIS
      get_step_count();
      get_step_average();
      display_step_count();
    } else {
      settings.HealthOff = true;
      health_service_events_unsubscribe();
      APP_LOG(APP_LOG_LEVEL_DEBUG, "Health off");
      snprintf(s_current_steps_buffer, sizeof(s_current_steps_buffer),
       "%s", "");
    }
  }

  Tuple *addzero_t = dict_find(iter, MESSAGE_KEY_AddZero12h);
  if (addzero_t) {
    settings.AddZero12h = addzero_t->value->int32 == 1;
  }

  Tuple *removezero_t = dict_find(iter, MESSAGE_KEY_RemoveZero24h);
  if (removezero_t) {
    settings.RemoveZero24h = removezero_t->value->int32 == 1;
  }

  Tuple *rotate_t = dict_find(iter, MESSAGE_KEY_Rotation);
  if (rotate_t) {
    settings.Rotation = rotate_t->value->int32 == 1;
    update_rotation_effect();
  }

   Tuple * useweather_t = dict_find(iter, MESSAGE_KEY_UseWeather);
   if (useweather_t) {
   settings.UseWeather = useweather_t->value->int32 == 1;
   }

  // Background Color
  Tuple * bg1_color_t = dict_find(iter, MESSAGE_KEY_Back1Color);
  if (bg1_color_t){
    settings.Back1Color = GColorFromHEX(bg1_color_t-> value -> int32);
  }
  Tuple * nbg1_color_t = dict_find(iter, MESSAGE_KEY_Back1ColorN);
  if (nbg1_color_t){
    settings.Back1ColorN = GColorFromHEX(nbg1_color_t-> value -> int32);
  }
  Tuple * tx1_color_t = dict_find(iter, MESSAGE_KEY_Text1Color);
  if (tx1_color_t){
    settings.Text1Color = GColorFromHEX(tx1_color_t-> value -> int32);
  }
  Tuple * ntx1_color_t = dict_find(iter, MESSAGE_KEY_Text1ColorN);
  if (ntx1_color_t){
    settings.Text1ColorN = GColorFromHEX(ntx1_color_t-> value -> int32);
  }
  ///////////////////////////////
  Tuple * hr_color_t = dict_find(iter, MESSAGE_KEY_HourColor);
  if (hr_color_t){
    settings.HourColor = GColorFromHEX(hr_color_t-> value -> int32);
  }
  Tuple * nthr_color_t = dict_find(iter, MESSAGE_KEY_HourColorN);
  if (nthr_color_t){
    settings.HourColorN = GColorFromHEX(nthr_color_t-> value -> int32);
  }
  Tuple * min_color_t = dict_find(iter, MESSAGE_KEY_MinColor);
  if (min_color_t){
    settings.MinColor = GColorFromHEX(min_color_t-> value -> int32);
  }
  Tuple * ntmin_color_t = dict_find(iter, MESSAGE_KEY_MinColorN);
  if (ntmin_color_t){
    settings.MinColorN = GColorFromHEX(ntmin_color_t-> value -> int32);
  }
  ///////////////////////////////
  Tuple * tx2_color_t = dict_find(iter, MESSAGE_KEY_Text2Color);
  if (tx2_color_t){
    settings.Text2Color = GColorFromHEX(tx2_color_t-> value -> int32);
  }
  Tuple * ntx2_color_t = dict_find(iter, MESSAGE_KEY_Text2ColorN);
  if (ntx2_color_t){
    settings.Text2ColorN = GColorFromHEX(ntx2_color_t-> value -> int32);
  }
   Tuple * tx3_color_t = dict_find(iter, MESSAGE_KEY_Text3Color);
  if (tx3_color_t){
    settings.Text3Color = GColorFromHEX(tx3_color_t-> value -> int32);
  }
  Tuple * ntx3_color_t = dict_find(iter, MESSAGE_KEY_Text3ColorN);
  if (ntx3_color_t){
    settings.Text3ColorN = GColorFromHEX(ntx3_color_t-> value -> int32);
  }
  Tuple * tx4_color_t = dict_find(iter,MESSAGE_KEY_Text4Color);
  if (tx4_color_t){
    settings.Text4Color = GColorFromHEX(tx4_color_t-> value -> int32);
    }
  Tuple * ntx4_color_t = dict_find(iter, MESSAGE_KEY_Text4ColorN);
  if(ntx4_color_t){
    settings.Text4ColorN = GColorFromHEX(ntx4_color_t-> value -> int32);
  }
  Tuple * tx5_color_t = dict_find(iter,MESSAGE_KEY_Text5Color);
  if (tx5_color_t){
    settings.Text5Color = GColorFromHEX(tx5_color_t-> value -> int32);
    }
  Tuple * ntx5_color_t = dict_find(iter, MESSAGE_KEY_Text5ColorN);
  if(ntx5_color_t){
    settings.Text5ColorN = GColorFromHEX(ntx5_color_t-> value -> int32);
  }
  
   
   //Control of data from http
  // Weather Cond
  // Tuple * wcond_t = dict_find(iter, MESSAGE_KEY_WeatherCond);
  // if (wcond_t){
  //   snprintf(condstring, sizeof(condstring), "%s", wcond_t -> value -> cstring);
  // }
  // Weather Temp
  Tuple * wtemp_t = dict_find(iter, MESSAGE_KEY_WeatherTemp);
  if (wtemp_t){
    snprintf(tempstring, sizeof(tempstring), "%s", wtemp_t -> value -> cstring);
    persist_write_string(CACHE_TEMPNOW, tempstring);
  }

   Tuple * wwind_t = dict_find(iter, MESSAGE_KEY_WeatherWind);
  if (wwind_t){
    snprintf(windstring, sizeof(windstring), "%s", wwind_t -> value -> cstring);
     persist_write_string(CACHE_WINDNOW, windstring);
  }
  

     Tuple * wwindave_t = dict_find(iter, MESSAGE_KEY_WindFore);
  if (wwindave_t){
    snprintf(windavestring, sizeof(windavestring), "%s", wwindave_t -> value -> cstring);
     persist_write_string(CACHE_WINDAVE, windavestring);
  }
  //Hour Sunrise and Sunset
  Tuple * sunrise_t = dict_find(iter, MESSAGE_KEY_HourSunrise);
  if (sunrise_t){
    HourSunrise = (int) sunrise_t -> value -> int32;
    
  }
  Tuple * sunset_t = dict_find(iter, MESSAGE_KEY_HourSunset);
  if (sunset_t){
    HourSunset = (int) sunset_t -> value -> int32;
    
  }


  Tuple * sunset_dt = dict_find(iter, MESSAGE_KEY_WEATHER_SUNSET_KEY);
  if (sunset_dt){
     snprintf(sunsetstring, sizeof(sunsetstring), "%s", sunset_dt -> value -> cstring);
     persist_write_string(CACHE_SUNSET, sunsetstring);
  }


   Tuple * sunrise_dt = dict_find(iter, MESSAGE_KEY_WEATHER_SUNRISE_KEY);
  if (sunrise_dt){
     snprintf(sunrisestring, sizeof(sunrisestring), "%s", sunrise_dt -> value -> cstring);
     persist_write_string(CACHE_SUNRISE, sunrisestring);
  }

  Tuple * sunset12_dt = dict_find(iter,  MESSAGE_KEY_WEATHER_SUNSET_KEY_12H);
  if (sunset12_dt){
     snprintf(sunsetstring12, sizeof(sunsetstring12), "%s", sunset12_dt -> value -> cstring);
     persist_write_string(CACHE_SUNSET12, sunsetstring12);
  }


   Tuple * sunrise12_dt = dict_find(iter, MESSAGE_KEY_WEATHER_SUNRISE_KEY_12H);
  if (sunrise12_dt){
     snprintf(sunrisestring12, sizeof(sunrisestring12), "%s", sunrise12_dt -> value -> cstring);
     persist_write_string(CACHE_SUNRISE12, sunrisestring12);
  }


   Tuple * iconnow_tuple = dict_find(iter, MESSAGE_KEY_IconNow);
  
  //////////Add in icons and forecast hi/lo temp////////////
  if (iconnow_tuple){
    snprintf(iconnowstring,sizeof(iconnowstring),"%s",weather_conditions[(int)iconnow_tuple->value->int32]);
    persist_write_string(CACHE_ICONNOW, iconnowstring);
    //  snprintf(forecast_result,sizeof(forecast_result),"%s","\U0000F002");
}


  Tuple * iconfore_tuple = dict_find(iter, MESSAGE_KEY_IconFore);
  if (iconfore_tuple){
    snprintf(iconforestring,sizeof(iconforestring),"%s",forecast_conditions[(int)iconfore_tuple->value->int32]);
    persist_write_string(CACHE_ICONFORE, iconforestring);
    //  snprintf(forecast_result,sizeof(forecast_result),"%s","\U0000F002");
}


   Tuple * iconwinddirnow_tuple = dict_find(iter, MESSAGE_KEY_WindIconNow);
 //    if (iconwinddirnow_tuple){
//     snprintf(windiconnowstring,sizeof(windiconnowstring),"%s",wind_direction[(int)iconwinddirnow_tuple->value->int32]);
//     //  snprintf(forecast_result,sizeof(forecast_result),"%s","\U0000F002");
// }
  if (iconwinddirnow_tuple){
  snprintf(windiconnowstring,sizeof(windiconnowstring),"%s",wind_direction[(int)iconwinddirnow_tuple->value->int32]);
   persist_write_string(CACHE_WINDDIRNOW, windiconnowstring);
  //settings_changed = true;  
  }


   Tuple * iconwinddirave_tuple = dict_find(iter, MESSAGE_KEY_WindIconAve);
//   if (iconwinddirave_tuple){
//     snprintf(windiconavestring,sizeof(windiconavestring),"%s",wind_direction[(int)iconwinddirave_tuple->value->int32]);
//     //  snprintf(forecast_result,sizeof(forecast_result),"%s","\U0000F002");
// }

  if (iconwinddirave_tuple){
    snprintf(windiconavestring,sizeof(windiconavestring),"%s",wind_direction[(int)iconwinddirave_tuple->value->int32]);
    persist_write_string(CACHE_WINDDIRAVE, windiconavestring);
  //   settings_changed = true;
  }


  Tuple * wforetemp_t = dict_find(iter, MESSAGE_KEY_TempFore);
  if (wforetemp_t){
    snprintf(temphistring, sizeof(temphistring), "%s", wforetemp_t -> value -> cstring);
    persist_write_string(CACHE_TEMPHI, temphistring);
  }
  
  Tuple * wforetemplow_t = dict_find(iter, MESSAGE_KEY_TempForeLow);
  if (wforetemplow_t){
    snprintf(templowstring, sizeof(templowstring), "%s", wforetemplow_t -> value -> cstring);
    persist_write_string(CACHE_TEMPLO, templowstring);
  }
  
  // Location
  Tuple * neigh_t = dict_find(iter, MESSAGE_KEY_NameLocation);
  if (neigh_t){
    snprintf(citistring, sizeof(citistring), "%s", neigh_t -> value -> cstring);
    persist_write_string(CACHE_CITY, citistring);
  }
  //Control of data gathered for http
  // APP_LOG(APP_LOG_LEVEL_DEBUG, "After loop %d temp is %s and City is %s and Wind is %s", s_loop, tempstring, citistring, windstring);
  // APP_LOG(APP_LOG_LEVEL_DEBUG, "Sunrise is %d Sunset is %d SunsetDisplay is %s", HourSunrise,HourSunset,sunsetstring);
  // if (strcmp(tempstring, "") != 0 && strcmp(citistring, "")){
  //   APP_LOG(APP_LOG_LEVEL_DEBUG, "GPS fully working at loop %d", s_loop);
  //   GPSOn = true;
  // } else{
  //   APP_LOG(APP_LOG_LEVEL_DEBUG, "Missing info at loop %d, GPS false", s_loop);
  //   GPSOn = false;
  // }

  //#ifdef DEBUG
    APP_LOG(APP_LOG_LEVEL_DEBUG, "Location Timezone is %s", citistring);
  //#endif
  if (strcmp(citistring, "") == 0 || strcmp(citistring,"NotSet") == 0 ){
  //  #ifdef DEBUG
      APP_LOG(APP_LOG_LEVEL_DEBUG, "Missing info at loop %d, citistring is %s, 1 is %d, 2 is %d", s_loop, citistring, strcmp(citistring, ""),strcmp(citistring,"NotSet"));
  //  #endif
  //   settings_changed = true;
  } else{
  //  #ifdef DEBUG
      APP_LOG(APP_LOG_LEVEL_DEBUG, "GPS on, loop %d, citistring is %s, 1 is %d, 2 is %d", s_loop, citistring, strcmp(citistring, ""),strcmp(citistring,"NotSet"));
  //  #endif
  //   settings_changed = true;
  }
  //End data gathered
  // Get display handlers
  Tuple * frequpdate = dict_find(iter, MESSAGE_KEY_UpSlider);
  if (frequpdate){
    settings.UpSlider = (int) frequpdate -> value -> int32;
    //Restart the counter
    s_countdown = settings.UpSlider;
  }
  Tuple * disntheme_t = dict_find(iter, MESSAGE_KEY_NightTheme);
  if (disntheme_t){
    if (disntheme_t -> value -> int32 == 0){
      settings.NightTheme = false;
      APP_LOG(APP_LOG_LEVEL_DEBUG, "NTHeme off");
    } else settings.NightTheme = true;
  } 

  time_t now = time(NULL);
  persist_write_int(CACHE_WEATHER_TIME, (int32_t)now);
  
 
  //Update colors
  layer_mark_dirty(s_canvas_to_be_rotated);
  layer_mark_dirty(s_canvas);
  layer_mark_dirty(s_canvas_sunset_icon);
  layer_mark_dirty(s_canvas_bt_icon);
  layer_mark_dirty(hour_area_layer);
  layer_mark_dirty(minute_area_layer);

  

  // Save the new settings to persistent storage
  prv_save_settings();
}



//Load main layer
static void window_load(Window * window){


  if (persist_exists(CACHE_TEMPNOW)) {
  persist_read_string(CACHE_TEMPNOW, tempstring, sizeof(tempstring));
  }
  if (persist_exists(CACHE_ICONNOW)) {
    persist_read_string(CACHE_ICONNOW, iconnowstring, sizeof(iconnowstring));
  }
  if (persist_exists(CACHE_CITY)) {
    persist_read_string(CACHE_CITY, citistring, sizeof(citistring));
  }

  if (persist_exists(CACHE_ICONFORE)) {
    persist_read_string(CACHE_ICONFORE, iconforestring, sizeof(iconforestring));
  }

  if (persist_exists(CACHE_WINDNOW)) {
    persist_read_string(CACHE_WINDNOW, windstring, sizeof(windstring));
  }

  if (persist_exists(CACHE_WINDAVE)) {
    persist_read_string(CACHE_WINDAVE, windavestring, sizeof(windavestring));
  }

  if (persist_exists(CACHE_TEMPHI)) {
    persist_read_string(CACHE_TEMPHI, temphistring, sizeof(temphistring));
  }

    if (persist_exists(CACHE_WINDDIRNOW)) {
    persist_read_string(CACHE_WINDDIRNOW, windiconnowstring, sizeof(windiconnowstring));
  }

    if (persist_exists(CACHE_WINDDIRAVE)) {
    persist_read_string(CACHE_WINDDIRAVE, windiconavestring, sizeof(windiconavestring));
  }

    if (persist_exists(CACHE_SUNSET)) {
    persist_read_string(CACHE_SUNSET, sunsetstring, sizeof(sunsetstring));
  }

    if (persist_exists(CACHE_SUNRISE)) {
    persist_read_string(CACHE_SUNRISE, sunrisestring, sizeof(sunrisestring));
  }

  if (persist_exists(CACHE_TEMPLO)) {
    persist_read_string(CACHE_TEMPLO, templowstring, sizeof(templowstring));
  }


  Layer * window_layer = window_get_root_layer(window);
  GRect bounds4 = layer_get_bounds(window_layer);
  s_canvas_to_be_rotated = layer_create(bounds4);
  layer_set_update_proc(s_canvas_to_be_rotated, layer_update_proc_pre_rotate);
  layer_add_child(window_layer, s_canvas_to_be_rotated);
  
 
  s_canvas = layer_create(bounds4);
    layer_set_update_proc(s_canvas, layer_update_proc);
    layer_add_child(window_layer, s_canvas);
  
  
  
  s_canvas_sunset_icon = layer_create(bounds4);
    layer_set_update_proc (s_canvas_sunset_icon, layer_update_proc_sunset);
    layer_add_child(window_layer, s_canvas_sunset_icon);
  
  s_canvas_bt_icon = layer_create(bounds4);
    layer_set_update_proc (s_canvas_bt_icon, layer_update_proc_bt);
    layer_add_child(window_layer, s_canvas_bt_icon);
  
  //GRect Steps = config.Steps[0];

  s_step_layer = text_layer_create (
        GRect(config.Steps[0].origin.x, config.Steps[0].origin.y, config.Steps[0].size.w,  config.Steps[0].size.h));

            
    // PBL_IF_ROUND_ELSE(
    // GRect((bounds4.size.w/2)+12, 26, bounds4.size.w, 20),  
    // GRect((bounds4.size.w/2), 22, (bounds4.size.w/2), 20))
  

    
    text_layer_set_background_color(s_step_layer, GColorClear);
    text_layer_set_font(s_step_layer,
                      FontSteps);
            //          fonts_get_system_font(FONT_KEY_GOTHIC_18_BOLD));
    text_layer_set_text_alignment(s_step_layer, (PBL_IF_ROUND_ELSE(GTextAlignmentLeft, GTextAlignmentRight)));
    layer_add_child(window_layer, text_layer_get_layer(s_step_layer));
  
  
 hour_area_layer = layer_create(bounds4);
    layer_add_child(window_get_root_layer(s_window), hour_area_layer);
    layer_set_update_proc(hour_area_layer, update_hour_area_layer);
  
  minute_area_layer = layer_create(bounds4);
    layer_add_child(window_get_root_layer(s_window), minute_area_layer);
    layer_set_update_proc(minute_area_layer, update_minute_area_layer);

  effect_layer_2 = effect_layer_create(bounds4);
  //effect_layer_add_effect(effect_layer_2, effect_rotate_90_degrees, (void *)true);  /////////CHANGE TRUE (rotate clockwise, or right) TO FALSE TO ROTATE anti-clockwise/left/THE OTHER WAY!//////////////
  effect_layer_add_effect(effect_layer_2, effect_rotate_90_degrees, (void *)settings.Rotation);
  layer_add_child(window_get_root_layer(s_window), effect_layer_get_layer(effect_layer_2));

}





static void window_unload(Window * window){
  layer_destroy(s_canvas_to_be_rotated);
  effect_layer_destroy(effect_layer_2);	
//    effect_layer_destroy(effect_layer_3);	
  //text_layer_destroy(s_sunset_icon_layer2);
  //text_layer_destroy(s_bt_icon_layer2);
  text_layer_destroy    (s_step_layer);
  //text_layer_destroy  (s_weather_icon_layer);
 // text_layer_destroy  (s_forecast_icon_layer);
  layer_destroy(s_canvas);
   layer_destroy(hour_area_layer);
  layer_destroy(minute_area_layer);
  layer_destroy(s_canvas_sunset_icon);
  layer_destroy(s_canvas_bt_icon);
  if (effect_layer != NULL) {
	  effect_layer_destroy(effect_layer);
  }
  window_destroy(s_window);
//  fonts_unload_custom_font(FontHour);
  fonts_unload_custom_font(FontIcon);
  fonts_unload_custom_font(FontIcon2);
  fonts_unload_custom_font(FontWeatherIcons);
  ffont_destroy(time_font);
}
void main_window_push(){
  s_window = window_create();
  window_set_window_handlers(s_window, (WindowHandlers){
    .load = window_load,
    .unload = window_unload,
  });
  window_stack_push(s_window, true);
  
//   update_time();
}
void main_window_update(int hours, int minutes, int weekday, int day){
  s_hours = hours;
  s_minutes = minutes;
  s_day = day;
  s_weekday = weekday;
  
  layer_mark_dirty(s_canvas);
  layer_mark_dirty(s_canvas_to_be_rotated);
  layer_mark_dirty(s_canvas_sunset_icon);
  layer_mark_dirty(s_canvas_bt_icon);
  layer_mark_dirty(hour_area_layer);
  layer_mark_dirty(minute_area_layer);
    
}

static void tick_handler(struct tm * time_now, TimeUnits changed){

  main_window_update(time_now -> tm_hour, time_now -> tm_min, time_now -> tm_wday, time_now -> tm_mday);
  //update_time();
  APP_LOG(APP_LOG_LEVEL_DEBUG, "Tick at %d", time_now -> tm_min);
  s_loop = 0;
  if (s_countdown == 0){
    //Reset
    s_countdown = settings.UpSlider;
  } else{
    s_countdown = s_countdown - 1;
  }
  APP_LOG(APP_LOG_LEVEL_DEBUG, "Countdown to update %d", s_countdown);
  // Evaluate if is day or night
  int nowthehouris = s_hours * 100 + s_minutes;
  if (HourSunrise <= nowthehouris && nowthehouris <= HourSunset){
    IsNightNow = false;
  } else{
    IsNightNow = true;
  }
  // Extra catch on sunrise and sunset
  if (nowthehouris == HourSunrise || nowthehouris == HourSunset){
    s_countdown = 1;
    s_suncalc_countdown = 0;
  }
  if (settings.NightTheme){
    //Extra catch around 1159 to gather information of today
    if (nowthehouris == 1159 && s_countdown > 5){
      s_countdown = 1;
      s_suncalc_countdown = 0;
    };
    // Change Color of background
    layer_mark_dirty(s_canvas_to_be_rotated);
    
  }
  // Get weather update every requested minutes and extra request 5 minutes earlier.
  // When weather is off, still refresh suncalc (sunrise/sunset), but on a much
  // longer fixed cycle instead of the (often 15-30 min) weather UpSlider interval.
  if (settings.UseWeather){
    if (s_countdown == 0 || s_countdown == 5){
      APP_LOG(APP_LOG_LEVEL_DEBUG, "Update weather at %d", time_now -> tm_min);
      request_watchjs();
    }
  } else {
    if (s_suncalc_countdown == 0){
      s_suncalc_countdown = SUNCALC_UPDATE_MINUTES;
      APP_LOG(APP_LOG_LEVEL_DEBUG, "Update suncalc only at %d", time_now -> tm_min);
      request_watchjs();
    } else {
      s_suncalc_countdown = s_suncalc_countdown - 1;
    }
  }

      time_t last_update = 0;
    if (persist_exists(CACHE_WEATHER_TIME)) {
      last_update = (time_t)persist_read_int(CACHE_WEATHER_TIME);
    }

    // Get the current time
    time_t now = time(NULL);

    // Calculate how many minutes have passed
    int minutes_elapsed = (now - last_update) / 60;

    // Assuming 'upslider' is available from your settings struct
    if (minutes_elapsed > (settings.UpSlider*1.5)) {
      // Overwrite the icon string with stale icon 
      // (e.g., "\U0000F07B" is the 'unknown' cloud from HybridToo)
      snprintf(iconnowstring, sizeof(iconnowstring), "\U0000F07B"); 
      
      // Optional: You could also clear the tempstring here if you want it blank
      // snprintf(tempstring, sizeof(tempstring), "--°"); 
    }
  //If GPS was off request weather every 15 minutes
  // if (!GPSOn){
  //     if (settings.UpSlider > 15){
  //       if (s_countdown % 15 == 0){
  //         APP_LOG(APP_LOG_LEVEL_DEBUG, "Attempt to request GPS on %d", time_now -> tm_min);
  //         request_watchjs();
  //       }
  //     }
  //   }  
 }

static void init(){
  // color_loser = ColorSelect(settings.Text3Color, settings.Text3ColorN);
  // color_winner = ColorSelect(settings.Text3Color, settings.Text3ColorN);
  
  prv_load_settings();
  // Listen for AppMessages
  //Starting loop at 0
  s_loop = 0;
  s_countdown = settings.UpSlider;
  s_suncalc_countdown = SUNCALC_UPDATE_MINUTES;
  //Clean vars
 // strcpy(tempstring, "");
  //strcpy(condstring, "");
 // strcpy(citistring, " ");
 // strcpy(windstring,"");
 // strcpy(sunsetstring, " ");
  // strcpy(iconnowstring, "");
  //  strcpy(iconforestring, "");
  //  strcpy(tempforestring, "");
  
  time_t now = time(NULL);
  struct tm *t = localtime(&now);
  s_hours=t->tm_hour;
  s_minutes=t->tm_min;
  s_day=t->tm_mday;
  s_weekday=t->tm_wday;
  //Register and open
  app_message_register_inbox_received(prv_inbox_received_handler);
  app_message_open(512, 512);
  // Ask the phone for weather/suncalc immediately on startup, instead of
  // waiting for the first periodic tick or a Bluetooth reconnect event.
  request_watchjs();
  // Load Fonts
   // allocate fonts
 // time_font =  ffont_create_from_resource(RESOURCE_ID_OPENSANSCON_FFONT);
   time_font =  ffont_create_from_resource(RESOURCE_ID_FONT_STEELFISH);
 // time_font = ffont_create_from_resource(RESOURCE_ID_DIN);
 /* FontHour = fonts_load_custom_font(resource_get_handle(
      PBL_IF_ROUND_ELSE(RESOURCE_ID_FONT_DINCON_BOLD_60,
              PBL_IF_MICROPHONE_ELSE(RESOURCE_ID_FONT_DINCON_BOLD_64,RESOURCE_ID_FONT_DINCON_BOLD_56))));*/
  #if defined (PBL_PLATFORM_EMERY) || defined (PBL_PLATFORM_GABBRO)
  FontDate = fonts_get_system_font(FONT_KEY_GOTHIC_24);
  FontIcon = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_WEATHERICONS_18));
  FontIcon2 = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_DRIPICONS_24));
  FontWeather = fonts_get_system_font(FONT_KEY_GOTHIC_24_BOLD);
  FontCity = PBL_IF_ROUND_ELSE(fonts_get_system_font(FONT_KEY_GOTHIC_18),fonts_get_system_font(FONT_KEY_GOTHIC_14));
  FontWeatherIcons = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_WEATHERICONS_26));
  FontSteps = fonts_get_system_font(FONT_KEY_GOTHIC_24_BOLD);
  FontWind = fonts_get_system_font(FONT_KEY_GOTHIC_24);
  #else
  FontDate = fonts_get_system_font(FONT_KEY_GOTHIC_18);
  FontIcon = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_WEATHERICONS_12));
  FontIcon2 = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_DRIPICONS_16));
  FontWeather = fonts_get_system_font(FONT_KEY_GOTHIC_18_BOLD);
  FontCity = PBL_IF_ROUND_ELSE(fonts_get_system_font(FONT_KEY_GOTHIC_14),fonts_get_system_font(FONT_KEY_GOTHIC_09));
  FontWeatherIcons = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_WEATHERICONS_18));
  FontSteps = fonts_get_system_font(FONT_KEY_GOTHIC_18_BOLD);
  FontWind = fonts_get_system_font(FONT_KEY_GOTHIC_18);
  #endif
  main_window_push();
  // Register with Event Services
  tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);
  if(!settings.HealthOff && step_data_is_available()){
    health_service_events_subscribe(health_handler,NULL);
    health_handler(HealthEventSignificantUpdate, NULL);
  }
  connection_service_subscribe((ConnectionHandlers){
    .pebble_app_connection_handler = bluetooth_vibe_icon
  });
  bluetooth_vibe_icon(connection_service_peek_pebble_app_connection());
 // handle_battery(battery_state_service_peek());
}
static void deinit(){
  tick_timer_service_unsubscribe();
  app_message_deregister_callbacks(); //Destroy the callbacks for clean up
//   tick_timer_service_unsubscribe();
  battery_state_service_unsubscribe();
  connection_service_unsubscribe();
  health_service_events_unsubscribe();
}
int main(){
  init();
  app_event_loop();
  deinit();
}
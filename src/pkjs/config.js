// Clay Config: see https://github.com/pebble/clay
module.exports = [
  {
    "type": "heading",
    "defaultValue": "Settings"
  },
  {
    "type": "section",
    "items": [
      {
        "type": "heading",
        "defaultValue": "Options"
      },
      {
           "type": "toggle",
           "messageKey": "Rotation",
           "label": "Watchface Rotation",
           "description":"On = 90 degress clockwise, Off = 270 degrees clockwise",
           "defaultValue": true,        
      },
      {
          "type": "toggle",
          "messageKey": "HealthOff",
          "label": "Switch off Steps",
          "defaultValue": true,
          "capabilities":["HEALTH"]
        },
        {
          "type": "toggle",
          "messageKey": "AddZero12h",
          "label": "Add leading zero to 12h time",
          "defaultValue": false
        },
        {
          "type": "toggle",
          "messageKey": "RemoveZero24h",
          "label": "Remove leading zero from 24h time",
          "defaultValue": false
        }
       ]
  },
  {
          "type": "submit",
          "defaultValue":"SAVE"
  },
  {
        "type": "section",
        "items": [
          {
            "type": "heading",
            "defaultValue": "Weather settings"
          },
          {
          "type": "toggle",
          "messageKey": "UseWeather",
          "label": "Show Weather",
          "description": "Sunset and sunrise times will still display if Weather is off",
          "defaultValue": true
          },     
          {
            "type": "toggle",
            "messageKey": "WeatherUnit",
            "label": "Temperature in Fahrenheit",
            "description" : "Off = °C, On = °F",
            "defaultValue": false
          },
            {
            "type": "select",
            "messageKey": "WindUnit",
            "label": "Wind speed",
            "defaultValue": "knots",
               "options": [
              {
                "label": "knots",
                "value": "kts"
              },
              {
                "label": "miles per hour",
                "value": "mph"
              },
                 {
                "label": "metres per second",
                "value": "ms"
              },
              {
                "label": "kilometres per hour",
                "value": "kph"
              }
            ]
          },
          {
            "type": "select",
            "messageKey": "WeatherProv",
            "defaultValue": "ds",
            "label": "Weather Provider",
            "options": [
              {
                "label": "OpenWeatherMap",
                "value": "owm"
              },
              // {
              //   "label": "WeatherUnderground",
              //   "value": "wu"
              // },
              {
                "label": "Open-Meteo",
                "value": "ds"
              }
            ]
          },
          {
               "type": "input",
               "messageKey": "Lat",
               "defaultValue": "",
               "label": "Manual Location - Latitude",
               "attributes": {
               "placeholder": "eg: 51.4962 (leave blank to use GPS)"
               }
             },
             {
                "type": "input",
                "messageKey": "Long",
                "defaultValue": "",
                "label": "Manual Location - Longitude",
                "description": "Leave both blank to use GPS location for sunrise & sunset times and weather. You can use <a href =https://www.google.com/maps>Google Maps</a> or <a href =https://www.openstreetmap.org/>OpenStreetMap</a> to find latitude & longitude.",
                "attributes": {
                  "placeholder": "eg: -0.0989 (leave blank to use GPS)"
                }
              },
          {
            "type": "input",
            "messageKey": "APIKEY_User",
            "defaultValue": "",
            "label": "OpenWeatherMap API Key",
            "description": "Not required for Open-Meteo. Register for a <a href =https://home.openweathermap.org/users/sign_up/>free personal OpenWeatherMap API key here</a>",
            "attributes": {
              "placeholder": "Paste your API Key here"
            }
          },
          // {
          //   "type": "input",
          //   "messageKey": "EmailPMKEY",
          //   "defaultValue": "",
          //   "label": "pmkey.xyz User",
          //   "description": "pmkey.xyz is a free service for Pebble users that allows you to safely store all your API keys in a single place. Check <a href=https://www.pmkey.xyz/>pmkey.xyz</a> ",
          //   "attributes": {
          //     "placeholder": "eg: jane.smith@pmkey.xyz",
          //     "type": "email"
          //   }
          // },
          // {
          //   "type": "input",
          //   "messageKey": "PINPMKEY",
          //   "defaultValue": "",
          //   "label": "pmkey.xyz PIN",
          //   "attributes": {
          //     "placeholder": "eg: 12345"
          //   }
          // },
          {
            "type": "slider",
            "messageKey": "UpSlider",
            "defaultValue": 30,
            "label": "Update frequency (minutes)",
            "description": "More frequent requests will drain your phone battery faster",
            "min": 15,
            "max": 120,
            "step": 15},
        ]
          },
          {
          "type": "submit",
          "defaultValue":"SAVE"
          },
  {
    "type": "section",
    "items": [
      {
        "type": "heading",
        "defaultValue": "Theme settings"
      },
      {
        "type": "color",
        "messageKey": "Back1Color",
        "defaultValue": "0x000000",
        "label": "Background"
      },
      {
        "type": "color",
        "messageKey": "HourColor",
        "defaultValue": "0x00FFFF",
        "label": "Hour Text"
      },
      {
        "type": "color",
        "messageKey": "MinColor",
        "defaultValue": "0xFFFFAA",
        "label": "Minute Text"
      }, 
      {
        "type": "color",
        "messageKey": "Text1Color",
        "defaultValue": "0xFFFFFF",
        "label": "Weather"
      },
       {
        "type": "color",
        "messageKey": "Text5Color",
        "defaultValue": "0xFFFFFF",
        "label": "Wind"
      }, 
      {
        "type": "color",
        "messageKey": "Text2Color",
        "defaultValue": "0xFFFFFF",
        "label": "Complications Left"
      }, 
       {
        "type": "color",
        "messageKey": "Text3Color",
        "defaultValue": "0xFFFFFF",
        "label": "Complications Right"
      }, 
      {
        "type":"color",
        "messageKey":"Text4Color",
        "defaultValue":"0xFFFFFF",
        "label":"Location"
      },
      {"type": "section",
       "items": [
         {
           "type": "heading",
           "defaultValue": "Night Theme",
           "size":4
         } ,
         {
           "type": "toggle",
           "messageKey": "NightTheme",
           "label": "Activate Night Theme",
           "defaultValue": false,        
         },
         {
           "type": "color",
           "messageKey": "Back1ColorN",
           "defaultValue": "0xFFFFFF",
           "label": "Background"
         },
         {
        "type": "color",
        "messageKey": "HourColorN",
        "defaultValue": "0x000000",
        "label": "Hour Text"
      },
      {
        "type": "color",
        "messageKey": "MinColorN",
        "defaultValue": "0x000000",
        "label": "Minute Text"
      }, 
         {
           "type": "color",
           "messageKey": "Text1ColorN",
           "defaultValue": "0x000000",
           "label": "Weather"
         }, 
       {
           "type": "color",
           "messageKey": "Text5ColorN",
           "defaultValue": "0x000000",
           "label": "Wind"
         }, 
         {
           "type": "color",
           "messageKey": "Text2ColorN",
           "defaultValue": "0x000000",
           "label": "Complications Left"
         },
          {
        "type": "color",
        "messageKey": "Text3ColorN",
        "defaultValue": "0x000000",
        "label": "Complications Right"
      }, 
         {
           "type":"color",
           "messageKey":"Text4ColorN",
           "defaultValue":"0x000000",
           "label":"Location"
         },
       ]
         }
       ]
      },
      {
          "type": "submit",
          "defaultValue":"SAVE"
          },
          {
          "type": "heading",
          "defaultValue": "version v4.0",
          "size":6
          },
          {
          "type": "heading",
          "defaultValue": "Made in UK",
          "size":6
          }
        ];
/**
 * @file rgb_colors.h
 * @brief Defines the RGB color type and its maximum component value.
 */

 #ifndef RGB_COLOR_H_
 #define RGB_COLOR_H_
 
 #include <stdint.h>
 
 /** @brief Maximum value for any single RGB color component (8-bit). */
 #define COLOR_RGB_MAX_VALUE  255U

 /**
  * @brief Structure representing an RGB color.
  */
 typedef struct
 {
     uint8_t r;  /*!< Red   component [0, COLOR_RGB_MAX_VALUE] */
     uint8_t g;  /*!< Green component [0, COLOR_RGB_MAX_VALUE] */
     uint8_t b;  /*!< Blue  component [0, COLOR_RGB_MAX_VALUE] */
 } rgb_color_t;

  
/* Colors used in the game */
extern const rgb_color_t color_red;  
extern const rgb_color_t color_green;
extern const rgb_color_t color_blue;
extern const rgb_color_t color_yellow;
extern const rgb_color_t color_turquoise;
extern const rgb_color_t color_white;
extern const rgb_color_t color_off;

 #endif /* RGB_COLOR_H_ */
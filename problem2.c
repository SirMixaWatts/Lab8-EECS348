#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// Function prototypes
double celsius_to_fahrenheit(double celsius);
double celsius_to_kelvin(double celsius);
double fahrenheit_to_celsius(double fahrenheit);
double fahrenheit_to_kelvin(double fahrenheit);
double kelvin_to_celsius(double kelvin);
double kelvin_to_fahrenheit(double kelvin);
void categorize_temperature(double celsius);
void print_weather_advisory(const char *category);

int main() {
    double temperature, converted_temp;
    char original_scale, target_scale;
    char buffer[100];
    
    printf("Temperature Conversion Program\n");
    printf("==============================\n\n");
    
    while (1) {
        // Get temperature value
        printf("Enter the temperature value (or 'q' to quit): ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Error reading input!\n");
            continue;
        }
        
        // Check for quit condition
        if (buffer[0] == 'q' || buffer[0] == 'Q') {
            printf("Goodbye!\n");
            break;
        }
        
        // Convert input to temperature
        if (sscanf(buffer, "%lf", &temperature) != 1) {
            printf("Invalid temperature! Please enter a valid number.\n\n");
            continue;
        }
        
        // Get original scale
        printf("Enter the original scale (C, F, or K): ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Error reading input!\n");
            continue;
        }
        
        if (sscanf(buffer, " %c", &original_scale) != 1) {
            printf("Invalid scale! Please enter C, F, or K.\n\n");
            continue;
        }
        
        original_scale = toupper(original_scale);
        if (original_scale != 'C' && original_scale != 'F' && original_scale != 'K') {
            printf("Invalid scale! Please enter C, F, or K.\n\n");
            continue;
        }
        
        // Validate temperature for Kelvin scale
        if (original_scale == 'K' && temperature < 0) {
            printf("Invalid temperature! Kelvin cannot be negative.\n\n");
            continue;
        }
        
        // Validate temperature for absolute zero
        if (original_scale == 'C' && temperature < -273.15) {
            printf("Invalid temperature! Below absolute zero (-273.15°C).\n\n");
            continue;
        }
        
        if (original_scale == 'F' && temperature < -459.67) {
            printf("Invalid temperature! Below absolute zero (-459.67°F).\n\n");
            continue;
        }
        
        // Get target scale
        printf("Enter the scale to convert to (C, F, or K): ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Error reading input!\n");
            continue;
        }
        
        if (sscanf(buffer, " %c", &target_scale) != 1) {
            printf("Invalid scale! Please enter C, F, or K.\n\n");
            continue;
        }
        
        target_scale = toupper(target_scale);
        if (target_scale != 'C' && target_scale != 'F' && target_scale != 'K') {
            printf("Invalid scale! Please enter C, F, or K.\n\n");
            continue;
        }
        
        // Perform conversion
        converted_temp = temperature; // Default: same scale
        
        if (original_scale == 'C') {
            if (target_scale == 'F') {
                converted_temp = celsius_to_fahrenheit(temperature);
            } else if (target_scale == 'K') {
                converted_temp = celsius_to_kelvin(temperature);
            }
        } else if (original_scale == 'F') {
            if (target_scale == 'C') {
                converted_temp = fahrenheit_to_celsius(temperature);
            } else if (target_scale == 'K') {
                converted_temp = fahrenheit_to_kelvin(temperature);
            }
        } else if (original_scale == 'K') {
            if (target_scale == 'C') {
                converted_temp = kelvin_to_celsius(temperature);
            } else if (target_scale == 'F') {
                converted_temp = kelvin_to_fahrenheit(temperature);
            }
        }
        
        // Display results
        printf("\nConversion Results:\n");
        printf("===================\n");
        printf("Original temperature: %.2f %c\n", temperature, original_scale);
        printf("Converted temperature: %.2f %c\n", converted_temp, target_scale);
        
        // Categorize temperature (always use Celsius for categorization)
        double temp_in_celsius;
        if (original_scale == 'C') {
            temp_in_celsius = temperature;
        } else if (original_scale == 'F') {
            temp_in_celsius = fahrenheit_to_celsius(temperature);
        } else { // Kelvin
            temp_in_celsius = kelvin_to_celsius(temperature);
        }
        
        categorize_temperature(temp_in_celsius);
        printf("\n");
    }
    
    return 0;
}

// Conversion functions
double celsius_to_fahrenheit(double celsius) {
    return (celsius * 9.0 / 5.0) + 32.0;
}

double celsius_to_kelvin(double celsius) {
    return celsius + 273.15;
}

double fahrenheit_to_celsius(double fahrenheit) {
    return (fahrenheit - 32.0) * 5.0 / 9.0;
}

double fahrenheit_to_kelvin(double fahrenheit) {
    return (fahrenheit - 32.0) * 5.0 / 9.0 + 273.15;
}

double kelvin_to_celsius(double kelvin) {
    return kelvin - 273.15;
}

double kelvin_to_fahrenheit(double kelvin) {
    return (kelvin - 273.15) * 9.0 / 5.0 + 32.0;
}

// Categorize temperature and print advisory
void categorize_temperature(double celsius) {
    const char *category;
    const char *advisory;
    
    if (celsius < 0) {
        category = "Freezing";
        advisory = "Wear heavy winter clothing and avoid prolonged exposure!";
    } else if (celsius < 10) {
        category = "Cold";
        advisory = "Wear a jacket and stay warm!";
    } else if (celsius < 25) {
        category = "Comfortable";
        advisory = "Perfect weather! Enjoy the outdoors.";
    } else if (celsius < 35) {
        category = "Hot";
        advisory = "Drink lots of water and stay in shade when possible!";
    } else {
        category = "Extreme Heat";
        advisory = "Stay indoors, drink plenty of fluids, and avoid strenuous activity!";
    }
    
    printf("Temperature category: %s\n", category);
    printf("Weather advisory: %s\n", advisory);
}
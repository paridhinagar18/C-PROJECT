#include <stdio.h>
#include <string.h>

// Structure to store monthly climatic data
struct Climate {
    char month[20];
    float temp_max;      // °C
    float temp_min;      // °C
    float humidity;      // %
    float wind_speed;    // km/h
};

union AirQuality {
    int aqi;
    char category[20];
};

// Function to calculate average temperature
float averageTemp(float tmax, float tmin) {
    return (tmax + tmin) / 2;
}

// Function to estimate AQI based on climatical factors
int predictAQI(struct Climate data) {
    float avg_temp = averageTemp(data.temp_max, data.temp_min);
   
    float aqi_value = (avg_temp * 2.0) + (data.humidity * 0.8) - (data.wind_speed * 1.2) + 30;

    if (aqi_value < 0) aqi_value = 0;
    if (aqi_value > 500) aqi_value = 500;

    return (int)aqi_value;
}

// Function to display AQI category
void displayAQICategory(int aqi) {
    printf("\nPredicted AQI: %d\n", aqi);

    if (aqi <= 50)
        printf("Air Quality: Good\n");
    else if (aqi <= 100)
        printf("Air Quality: Moderate\n");
    else if (aqi <= 200)
        printf("Air Quality: Unhealthy for Sensitive Groups \n");
    else if (aqi <= 300)
        printf("Air Quality: Unhealthy \n");
    else if (aqi <= 400)
        printf("Air Quality: Very Unhealthy \n");
    else
        printf("Air Quality: Hazardous \n");
}

int main() {
    struct Climate data[1];    // array for one month
    union AirQuality air;
    int i;

    printf("-------- AIR QUALITY PREDICTION: DEHRADUN --------\n");
    printf("Enter month name: ");
    scanf("%s", data[0].month);

    printf("\nEnter average monthly climatic data for %s:\n", data[0].month);
    printf("Max Temperature : ");
    scanf("%f", &data[0].temp_max);
    printf("Min Temperature : ");
    scanf("%f", &data[0].temp_min);
    printf("Average Humidity : ");
    scanf("%f", &data[0].humidity);
    printf("Average Wind Speed : ");
    scanf("%f", &data[0].wind_speed);

    air.aqi = predictAQI(data[0]);

    printf("\n------- MONTHLY AIR QUALITY REPORT -------\n");
    printf("Month: %s\n", data[0].month);
    displayAQICategory(air.aqi);

    return 0;
}

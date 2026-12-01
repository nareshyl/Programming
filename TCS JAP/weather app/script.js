
const API_KEY = "YOUR_OPENWEATHERMAP_API_KEY";

const form = document.getElementById("weatherForm");
const cityInput = document.getElementById("city");
const result = document.getElementById("weatherResult");
const message = document.getElementById("message");

form.addEventListener("submit", async function(event) {

    event.preventDefault();

    const city = cityInput.value.trim();

    if (city === "") {
        message.textContent = "Please enter a city name!";
        return;
    }

    message.textContent = "Loading weather...";
    result.innerHTML = "";

    try {

        const url =
            `https://api.openweathermap.org/data/2.5/weather?q=${encodeURIComponent(city)}&appid=${API_KEY}&units=metric`;

        const response = await fetch(url);

        if (!response.ok) {
            throw new Error("City not found or API error!");
        }

        const data = await response.json();

        message.textContent =
            `Weather in ${data.name}, ${data.sys.country}`;

        result.innerHTML = `
            <div class="weather-card">
                <h3>🌡 Temperature</h3>
                <p class="value">${data.main.temp} °C</p>
            </div>

            <div class="weather-card">
                <h3>☁️ Condition</h3>
                <p class="value">${data.weather[0].main}</p>
                <img
                    src="https://openweathermap.org/img/wn/${data.weather[0].icon}@2x.png"
                    alt="Weather icon"
                >
            </div>

            <div class="weather-card">
                <h3>💧 Humidity</h3>
                <p class="value">${data.main.humidity}%</p>
            </div>
        `;

    } catch (error) {

        message.textContent = error.message;

    }

});

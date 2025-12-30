#include <WiFi.h>
#include <WebServer.h>

// WiFi credentials
const char* ssid = "YOUR_WIFI_SSID"; // Replace with your WiFi SSID
const char* password = "YOUR_WIFI_PASSWORD"; // Replace with your WiFi password

WebServer server(80);

// Buzzer pin
const int buzzerPin = 27;

// Song definitions (frequency and duration)
const int happyBirthday[] = {
  262, 262, 294, 262, 349, 330,       // "Happy birthday to you"
  262, 262, 294, 262, 392, 349,       // "Happy birthday to you"
  262, 262, 523, 440, 349, 330, 294,  // "Happy birthday dear [Name]"
  466, 466, 440, 349, 392, 349        // "Happy birthday to you"
};

const int happyBirthdayDurations[] = {
  500, 500, 500, 500, 500, 1000,      // "Happy birthday to you"
  500, 500, 500, 500, 1000, 1000,     // "Happy birthday to you"
  500, 500, 500, 500, 500, 500, 1000, // "Happy birthday dear [Name]"
  500, 500, 500, 500, 1000, 1000      // "Happy birthday to you"
};


const int maryHadALittleLamb[] = {
  330, 294, 262, 294, 330, 330, 330, // Original first part
  294, 294, 294, 330, 392, 392, 330, // Repeated part with slight variation
  294, 262, 294, 330, 330, 330, 330, // Added variation with a longer phrase
  294, 294, 330, 294, 262, 330, 294, // Repeated section and closure
  330, 262, 294, 330, 262             // Ending part with slight variation
};

const int maryHadALittleLambDurations[] = {
  500, 500, 500, 500, 500, 500, 1000, // Original first part
  500, 500, 1000, 500, 500, 1000,     // Repeated part with slight variation
  500, 500, 500, 500, 500, 500, 1000, // Added variation with a longer phrase
  500, 500, 500, 500, 500, 500, 1000, // Repeated section and closure
  500, 500, 500, 500, 1000           // Ending part with slight variation
};


const int twinkleTwinkle[] = {
  262, 262, 392, 392, 440, 440, 392,  // First part
  349, 349, 330, 330, 294, 294, 262,  // Second part
  392, 392, 349, 349, 330, 330, 294,  // Repeated part for variation
  392, 392, 440, 440, 392, 392, 440,  // New variation
  349, 349, 330, 330, 294, 294, 262   // Repeating final line for closure
};

const int twinkleTwinkleDurations[] = {
  500, 500, 500, 500, 500, 500, 1000, // First part
  500, 500, 500, 500, 500, 500, 1000, // Second part
  500, 500, 500, 500, 500, 500, 1000, // Repeated part for variation
  500, 500, 500, 500, 500, 500, 1000, // New variation
  500, 500, 500, 500, 500, 500, 1000  // Repeating final line for closure
};


const int odeToJoy[] = {
  392, 392, 440, 466, 392, 392, 349, 330,
  392, 392, 440, 466, 392, 349, 349, 330,
  330, 330, 349, 370, 392, 392, 370, 349,
  330, 330, 349, 370, 392, 370, 370, 349,
  392, 392, 440, 466, 392, 392, 349, 330,
  392, 392, 440, 466, 392, 349, 349, 330,
  330, 330, 349, 370, 392, 392, 370, 349,
  330, 330, 349, 370, 392, 370, 370, 349
};

const int odeToJoyDurations[] = {
  250, 250, 250, 250, 500, 250, 250, 250,  // 1st line
  250, 250, 250, 250, 500, 250, 250, 250,  // 2nd line
  250, 250, 250, 250, 500, 250, 250, 250,  // 3rd line
  250, 250, 250, 250, 500, 250, 250, 250,  // 4th line
  250, 250, 250, 250, 500, 250, 250, 250,  // 5th line
  250, 250, 250, 250, 500, 250, 250, 250,  // 6th line
  250, 250, 250, 250, 500, 250, 250, 250,  // 7th line
  250, 250, 250, 250, 500, 250, 250, 250   // 8th line
};

const int jingleBells[] = {
  392, 392, 392, 392, 392, 392, 392, 392, 392, 392, 392, 392, 392, 392, 392, 392,   // "Jingle Bells, Jingle Bells"
  392, 392, 392, 392, 440, 440, 440, 440, 392, 392, 392, 392, 392, 392, 440, 440,   // "Jingle All the Way"
  392, 392, 392, 392, 392, 392, 392, 392, 440, 440, 440, 440, 392, 392, 392, 392,   // "Oh! What fun it is to ride"
  392, 392, 392, 392, 392, 392, 392, 392, 392, 392, 392, 392                       // "In a one-horse open sleigh"
};

const int jingleBellsDurations[] = {
  250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250,   // First part, each note is a quarter note
  250, 250, 250, 250, 500, 250, 250, 500, 250, 250, 250, 250, 250, 250, 500, 250,   // Second part, rhythm matches the lyrics
  250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 500, 250, 250, 250,   // Third part
  250, 250, 250, 250, 250, 250, 250, 500, 250, 250, 250, 250                       // Final part, ending on a pause
};


const int superMarioBrosTheme[] = {
  659, 659, 0, 659, 0, 523, 659, 0, 784, 0, 392, 0, 523, 0, 392, 0, 330, 0, 349, 0, 
  523, 0, 440, 0, 392, 0, 349, 0, 330, 0, 294, 0, 330, 0, 349, 0, 392, 0, 330, 0, 
  392, 0, 440, 0, 392, 0, 349, 0, 330, 0, 294, 0, 330, 0, 349, 0, 392, 0, 330, 0,
  392, 0, 440, 0, 392
};

const int superMarioBrosThemeDurations[] = {
  250, 250, 125, 250, 125, 250, 250, 125, 250, 125, 250, 125, 250, 125, 250, 125, 
  250, 125, 250, 125, 250, 125, 250, 125, 250, 125, 250, 125, 250, 125, 250, 125,
  250, 125, 250, 125, 250, 125, 250, 125, 250, 125, 250, 125, 250, 125, 250, 125, 
  250, 125, 250, 125, 250, 125, 250, 125, 250
};


const int furElise[] = {
  330, 311, 330, 311, 330, 262, 294, 330,
  262, 294, 330, 262, 294, 330, 262, 294,
  330, 311, 330, 311, 330, 262, 294, 330,
  262, 294, 330, 262, 294, 330, 262, 294
};

const int furEliseDurations[] = {
  250, 250, 250, 250, 250, 250, 250, 250,  // First line
  250, 250, 250, 250, 250, 250, 250, 250,  // Second line
  250, 250, 250, 250, 250, 250, 250, 250,  // Third line
  250, 250, 250, 250, 250, 250, 250, 250   // Fourth line
};


const int whenTheSaints[] = {
  392, 392, 392, 392, 440, 392, 392, 349,
  330, 330, 349, 392, 349, 330, 294, 262,
  392, 392, 392, 392, 440, 392, 392, 349,
  330, 330, 349, 392, 349, 330, 294, 262
};

const int whenTheSaintsDurations[] = {
  500, 500, 500, 500, 1000, 500, 500, 1000, // Phrase 1
  500, 500, 500, 1000, 500, 500, 500, 1000, // Phrase 2
  500, 500, 500, 500, 1000, 500, 500, 1000, // Phrase 3
  500, 500, 500, 1000, 500, 500, 500, 1000  // Phrase 4
};


const int starWarsTheme[] = {
  440, 440, 440, 349, 523, 440, 349, 523, 440, // "Star Wars" opening phrase
  0, 659, 0, 659, 0, 659, 698, 523, 415, 349, 523, 440, // "Star Wars" melody
  0, 440, 440, 440, 349, 523, 440, 349, 523, 440, // 2nd phrase
  0, 659, 0, 659, 0, 659, 698, 523, 415, 349, 523, 440 // Final phrase
};

const int starWarsThemeDurations[] = {
  500, 500, 500, 350, 150, 500, 350, 150, 650, // Phrase 1
  500, 150, 150, 150, 150, 150, 350, 150, 350, 150, 150, 650, // Phrase 2
  500, 500, 500, 500, 350, 150, 500, 350, 150, 650, // Phrase 3
  500, 150, 150, 150, 150, 150, 350, 150, 350, 150, 150, 650 // Phrase 4
};


// Non-blocking song playback variables
unsigned long previousNoteTime = 0;
int currentNote = 0;
int totalNotes = 0;
const int* currentSongNotes = nullptr;
const int* currentSongDurations = nullptr;
String currentSongName = "";
bool songPlaying = false;
bool stopSongFlag = false;
bool darkMode = false;

void stopCurrentSong() {
  stopSongFlag = true;
  noTone(buzzerPin);
  songPlaying = false;
  currentSongName = "";
  currentNote = 0;
  totalNotes = 0;
  currentSongNotes = nullptr;
  currentSongDurations = nullptr;
}

void updateSongPlayback() {
  if (!songPlaying || stopSongFlag) return;
  
  unsigned long currentTime = millis();
  
  if (currentNote == 0) {
    // Start playing the first note
    if (currentSongNotes[0] != 0) {
      tone(buzzerPin, currentSongNotes[0]);
    }
    previousNoteTime = currentTime;
    currentNote++;
  } else if (currentNote < totalNotes) {
    // Check if it's time to play the next note
    if (currentTime - previousNoteTime >= (unsigned long)currentSongDurations[currentNote - 1]) {
      noTone(buzzerPin);
      
      if (currentSongNotes[currentNote] != 0) {
        tone(buzzerPin, currentSongNotes[currentNote]);
      }
      
      previousNoteTime = currentTime;
      currentNote++;
    }
  } else {
    // Song finished
    noTone(buzzerPin);
    songPlaying = false;
    currentSongName = "";
    currentNote = 0;
    totalNotes = 0;
    currentSongNotes = nullptr;
    currentSongDurations = nullptr;
  }
}

String getStatusJSON() {
  return "{\"playing\":" + String(songPlaying ? "true" : "false") + 
         ",\"currentSong\":\"" + currentSongName + "\"" +
         ",\"darkMode\":" + String(darkMode ? "true" : "false") + "}";
}

void handleStatus() {
  server.send(200, "application/json", getStatusJSON());
}

void handlePlaySong(const int notes[], const int durations[], int length, const char* songName) {
  if (!songPlaying) {
    stopSongFlag = false;
    songPlaying = true;
    currentSongName = songName;
    currentSongNotes = notes;
    currentSongDurations = durations;
    currentNote = 0;
    totalNotes = length;
    server.send(200, "application/json", getStatusJSON());
  } else {
    server.send(200, "application/json", "{\"error\":\"Another song is already playing\"}");
  }
}

void handleStop() {
  stopCurrentSong();
  server.send(200, "application/json", getStatusJSON());
}

void handleToggleTheme() {
  darkMode = !darkMode;
  server.send(200, "application/json", getStatusJSON());
}

void handleHappyBirthday() {
  handlePlaySong(happyBirthday, happyBirthdayDurations, sizeof(happyBirthday) / sizeof(happyBirthday[0]), "Happy Birthday");
}

void handleMaryHadALittleLamb() {
  handlePlaySong(maryHadALittleLamb, maryHadALittleLambDurations, sizeof(maryHadALittleLamb) / sizeof(maryHadALittleLamb[0]), "Mary Had a Little Lamb");
}

void handleTwinkleTwinkle() {
  handlePlaySong(twinkleTwinkle, twinkleTwinkleDurations, sizeof(twinkleTwinkle) / sizeof(twinkleTwinkle[0]), "Twinkle Twinkle Little Star");
}

void handleOdeToJoy() {
  handlePlaySong(odeToJoy, odeToJoyDurations, sizeof(odeToJoy) / sizeof(odeToJoy[0]), "Ode to Joy");
}

void handleJingleBells() {
  handlePlaySong(jingleBells, jingleBellsDurations, sizeof(jingleBells) / sizeof(jingleBells[0]), "Jingle Bells");
}

void handleSuperMarioBrosTheme() {
  handlePlaySong(superMarioBrosTheme, superMarioBrosThemeDurations, sizeof(superMarioBrosTheme) / sizeof(superMarioBrosTheme[0]), "Super Mario Bros Theme");
}

void handleFurElise() {
  handlePlaySong(furElise, furEliseDurations, sizeof(furElise) / sizeof(furElise[0]), "Fur Elise");
}

void handleWhenTheSaints() {
  handlePlaySong(whenTheSaints, whenTheSaintsDurations, sizeof(whenTheSaints) / sizeof(whenTheSaints[0]), "When The Saints Go Marching In");
}

void handleStarWarsTheme() {
  handlePlaySong(starWarsTheme, starWarsThemeDurations, sizeof(starWarsTheme) / sizeof(starWarsTheme[0]), "Star Wars Theme");
}

void handleRoot() {
  String html = R"=====(
<!DOCTYPE html>
<html>
<head>
  <title>ESP32 Music Player</title>
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <style>
    :root {
      --bg-color: #f5f5f5;
      --text-color: #333;
      --card-bg: #ffffff;
      --card-border: #e0e0e0;
      --primary: #4CAF50;
      --primary-hover: #3e8e41;
      --secondary: #f44336;
      --secondary-hover: #d32f2f;
      --theme-toggle: #2196F3;
    }
    
    .dark-mode {
      --bg-color: #121212;
      --text-color: #f5f5f5;
      --card-bg: #1e1e1e;
      --card-border: #333;
      --primary: #2E7D32;
      --primary-hover: #1B5E20;
      --secondary: #C62828;
      --secondary-hover: #B71C1C;
      --theme-toggle: #0D47A1;
    }
    
    body {
      font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
      background-color: var(--bg-color);
      color: var(--text-color);
      margin: 0;
      padding: 20px;
      transition: all 0.3s ease;
    }
    
    .container {
      max-width: 800px;
      margin: 0 auto;
    }
    
    h1 {
      text-align: center;
      color: var(--primary);
      margin-bottom: 30px;
    }
    
    .status-bar {
      background-color: var(--card-bg);
      border: 1px solid var(--card-border);
      border-radius: 8px;
      padding: 15px;
      margin-bottom: 20px;
      text-align: center;
      box-shadow: 0 2px 5px rgba(0,0,0,0.1);
    }
    
    .song-grid {
      display: grid;
      grid-template-columns: repeat(auto-fill, minmax(200px, 1fr));
      gap: 15px;
      margin-bottom: 20px;
    }
    
    .song-card {
      background-color: var(--card-bg);
      border: 1px solid var(--card-border);
      border-radius: 8px;
      padding: 15px;
      text-align: center;
      cursor: pointer;
      transition: transform 0.2s, box-shadow 0.2s;
      box-shadow: 0 2px 5px rgba(0,0,0,0.1);
    }
    
    .song-card:hover {
      transform: translateY(-3px);
      box-shadow: 0 4px 8px rgba(0,0,0,0.15);
    }
    
    .song-card h3 {
      margin-top: 0;
      color: var(--primary);
    }
    
    button {
      padding: 10px 20px;
      border: none;
      border-radius: 5px;
      font-size: 16px;
      cursor: pointer;
      transition: background-color 0.3s;
      margin: 5px;
    }
    
    .play-btn {
      background-color: var(--primary);
      color: white;
    }
    
    .play-btn:hover {
      background-color: var(--primary-hover);
    }
    
    .stop-btn {
      background-color: var(--secondary);
      color: white;
    }
    
    .stop-btn:hover {
      background-color: var(--secondary-hover);
    }
    
    .theme-btn {
      background-color: var(--theme-toggle);
      color: white;
    }
    
    .now-playing {
      font-weight: bold;
      color: var(--primary);
      animation: pulse 1.5s infinite;
    }
    
    @keyframes pulse {
      0% { opacity: 1; }
      50% { opacity: 0.6; }
      100% { opacity: 1; }
    }
    
    @media (max-width: 600px) {
      .song-grid {
        grid-template-columns: 1fr;
      }
    }
  </style>
</head>
<body>
  <div class="container">
    <h1>🎶 Music Player</h1>
    
    <div class="status-bar">
      <div id="status-text">Ready to play music</div>
      <div id="now-playing"></div>
    </div>
    
    <div class="song-grid">
      <div class="song-card" onclick="playSong('happybirthday')">
        <h3>Happy Birthday</h3>
        <button class="play-btn">Play</button>
      </div>
      
      <div class="song-card" onclick="playSong('maryhadalittlelamb')">
        <h3>Mary Had a Little Lamb</h3>
        <button class="play-btn">Play</button>
      </div>
      
      <div class="song-card" onclick="playSong('twinkletwinkle')">
        <h3>Twinkle Twinkle</h3>
        <button class="play-btn">Play</button>
      </div>
      
      <div class="song-card" onclick="playSong('odetojoy')">
        <h3>Ode to Joy</h3>
        <button class="play-btn">Play</button>
      </div>
      
      <div class="song-card" onclick="playSong('jinglebells')">
        <h3>Jingle Bells</h3>
        <button class="play-btn">Play</button>
      </div>
      
      <div class="song-card" onclick="playSong('supermariobros')">
        <h3>Super Mario Bros</h3>
        <button class="play-btn">Play</button>
      </div>
      
      <div class="song-card" onclick="playSong('furelise')">
        <h3>Fur Elise</h3>
        <button class="play-btn">Play</button>
      </div>
      
      <div class="song-card" onclick="playSong('whenthesaints')">
        <h3>When The Saints</h3>
        <button class="play-btn">Play</button>
      </div>
      
      <div class="song-card" onclick="playSong('starwarstheme')">
        <h3>Star Wars Theme</h3>
        <button class="play-btn">Play</button>
      </div>
    </div>
    
    <div style="text-align: center; margin-top: 20px;">
      <button class="stop-btn" onclick="stopSong()">Stop</button>
      <button class="theme-btn" onclick="toggleTheme()">Toggle Theme</button>
    </div>
  </div>
  
  <script>
    let darkMode = false;
    let currentSong = "";
    let statusInterval;
    
    function updateStatus() {
      fetch('/status')
        .then(response => response.json())
        .then(data => {
          const statusText = document.getElementById('status-text');
          const nowPlaying = document.getElementById('now-playing');
          
          if (data.playing) {
            statusText.textContent = "Currently playing:";
            nowPlaying.innerHTML = `<span class="now-playing">${data.currentSong}</span>`;
          } else {
            statusText.textContent = "Ready to play music";
            nowPlaying.textContent = "";
          }
          
          // Update dark mode
          darkMode = data.darkMode;
          document.body.className = darkMode ? "dark-mode" : "";
        })
        .catch(error => {
          console.error("Error fetching status:", error);
        });
    }
    
    function playSong(song) {
      fetch('/' + song)
        .then(response => response.json())
        .then(data => {
          if (!data.error) {
            updateStatus();
          } else {
            alert(data.error);
          }
        });
    }
    
    function stopSong() {
      fetch('/stop')
        .then(response => response.json())
        .then(data => {
          updateStatus();
        });
    }
    
    function toggleTheme() {
      fetch('/toggletheme')
        .then(response => response.json())
        .then(data => {
          updateStatus();
        });
    }
    
    // Start polling for status updates
    statusInterval = setInterval(updateStatus, 1000);
    updateStatus(); // Initial update
  </script>
</body>
</html>
)=====";
  
  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  pinMode(buzzerPin, OUTPUT);

  // Connect to WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("\nFailed to connect to WiFi. Please check credentials.");
    while(1) delay(1000);
  }
  
  Serial.println("\nConnected to WiFi");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  // Set up server routes
  server.on("/", handleRoot);
  server.on("/status", handleStatus);
  server.on("/happybirthday", handleHappyBirthday);
  server.on("/maryhadalittlelamb", handleMaryHadALittleLamb);
  server.on("/twinkletwinkle", handleTwinkleTwinkle);
  server.on("/odetojoy", handleOdeToJoy);
  server.on("/jinglebells", handleJingleBells);
  server.on("/supermariobros", handleSuperMarioBrosTheme);
  server.on("/furelise", handleFurElise);
  server.on("/whenthesaints", handleWhenTheSaints);
  server.on("/starwarstheme", handleStarWarsTheme);
  server.on("/stop", handleStop);
  server.on("/toggletheme", handleToggleTheme);

  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
  updateSongPlayback(); // Handle non-blocking song playback
}
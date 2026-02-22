


#include <ArduinoOTA.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>

const char* ssid="MARK_XVIII_wlink_2.4";
const char* password="CLB393DC6F*@+";

WebServer server(80);
Preferences prefs;

String notes[10];
int currentTab = 0;

String page(){
String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width,initial-scale=1">
<style>
body{font-family:Arial;margin:0}
.tabs button{padding:10px;margin:2px}
.container{display:flex;height:90vh}
textarea{width:50%;height:100%;font-size:16px}
.preview{width:50%;padding:10px;border-left:2px solid gray;overflow:auto}
</style>
</head>
<body>

<div class="tabs">
)rawliteral";

for(int i=0;i<10;i++){
html += "<button onclick='loadTab("+String(i)+")'>"+String(i+1)+"</button>";
}

html += R"rawliteral(
</div>

<div class="container">
<textarea id="editor" oninput="update()"></textarea>
<div id="preview" class="preview"></div>
</div>

<button onclick="save()">SAVE</button>

<script>
let tab=0;

function loadTab(t){
tab=t;
fetch("/get?tab="+t)
.then(r=>r.text())
.then(d=>{
document.getElementById("editor").value=d;
update();
});
}

function update(){
let txt=document.getElementById("editor").value;
document.getElementById("preview").innerHTML=txt.replace(/\n/g,"<br>");
}

function save(){
let txt=document.getElementById("editor").value;
fetch("/save?tab="+tab+"&t="+encodeURIComponent(txt));
}

loadTab(0);
</script>
</body>
</html>
)rawliteral";

return html;
}

void handleRoot(){
server.send(200,"text/html",page());
}

void handleGet(){
int tab=server.arg("tab").toInt();
server.send(200,"text/plain",notes[tab]);
}

void handleSave(){
int tab=server.arg("tab").toInt();
notes[tab]=server.arg("t");
prefs.putString(("n"+String(tab)).c_str(),notes[tab]);
server.send(200,"text/plain","Saved ✔");
}

void setup(){
Serial.begin(115200);
prefs.begin("notes",false);

for(int i=0;i<10;i++)
notes[i]=prefs.getString(("n"+String(i)).c_str(),"Write here...");

WiFi.begin(ssid,password);
while(WiFi.status()!=WL_CONNECTED) delay(500);
Serial.println(WiFi.localIP());

server.on("/",handleRoot);
server.on("/get",handleGet);
server.on("/save",handleSave);
server.begin();
}

void loop(){
server.handleClient();
}
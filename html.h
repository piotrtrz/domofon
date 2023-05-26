#ifndef _html_H_
#define _html_H_

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML>
<html>
<head>
  <title>Brama ul. Długa 22</title>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <link rel="stylesheet" href="https://cdn.jsdelivr.net/npm/bulma@0.9.4/css/bulma.min.css">
</head>
<body>
  <section class="section">
  <div class="container">
    <h1 class="title">Bramowe otwieradło</h1>
    <button class="button is-primary is-large is-fullwidth" onclick="onButtonClick(this)">Otwórz bramę</button>
  </div>
</section>
  <script>
    function onButtonClick(element) {
      var xhr = new XMLHttpRequest();
      xhr.open("GET", "/open", true);
      xhr.send();
    }
  </script>
  <script type="module">
    import { initializeApp } from "https://www.gstatic.com/firebasejs/9.22.0/firebase-app.js";
    import { getAnalytics } from "https://www.gstatic.com/firebasejs/9.22.0/firebase-analytics.js";
    const firebaseConfig = {
      apiKey: "AIzaSyCdz_nlSCi1P3wOXeM5X4ubS_JUWR7cfeg",
      authDomain: "brama-bd19d.firebaseapp.com",
      projectId: "brama-bd19d",
      storageBucket: "brama-bd19d.appspot.com",
      messagingSenderId: "895992490719",
      appId: "1:895992490719:web:1f06005f630e27d7fa176a",
      measurementId: "G-CQQLYLQXY1"
    };
    const app = initializeApp(firebaseConfig);
    const analytics = getAnalytics(app);
  </script>
</body>
</html>
)rawliteral";

#endif

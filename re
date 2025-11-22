<!doctype html>
<html lang="ja">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">

<title>会場マップ — Stylish NF Map</title>

<!-- Leaflet -->
<link rel="stylesheet" href="https://unpkg.com/leaflet@1.9.4/dist/leaflet.css">
<script src="https://unpkg.com/leaflet@1.9.4/dist/leaflet.js"></script>

<style>
  body {
    margin: 0;
    background: #0b0b0f;
    font-family: "Noto Sans JP", sans-serif;
    color: #fff;
  }

  /* 全画面マップ */
  #map {
    width: 100%;
    height: 100vh;
  }

  /* --- フィルターバー（浮遊） --- */
  .filter-floating {
    position: absolute;
    top: 20px;
    left: 50%;
    transform: translateX(-50%);
    display: flex;
    gap: 12px;
    padding: 12px 18px;
    background: rgba(255,255,255,0.08);
    backdrop-filter: blur(12px);
    border-radius: 16px;
    border: 1px solid rgba(255,255,255,0.15);
    box-shadow: 0 8px 28px rgba(0,0,0,0.4);
    z-index: 9999;
  }

  .filter-btn {
    display: flex;
    flex-direction: column;
    align-items: center;
    gap: 6px;
    font-size: 12px;
    cursor: pointer;
    padding: 8px 12px;
    border-radius: 10px;
    transition: 0.2s ease;
    color: #ddd;
  }
  .filter-btn.active {
    background: rgba(255,255,255,0.18);
    color: #fff;
  }
  .filter-icon {
    width: 22px;
    height: 22px;
    border-radius: 50%;
  }

  /* カラー */
  .stage { background:#ff6b6b; }
  .food { background:#6bff8f; }
  .indoor { background:#6bbaff; }
  .cafe { background:#ffb86b; }

  /* マーカーポップアップ（スタイリッシュ版） */
  .popup-card {
    padding: 8px;
    font-size: 14px;
    color: #000;
  }
  .popup-card-title {
    font-weight: bold;
    margin-bottom: 4px;
  }

  /* スマホ用：フィルターを下部固定に */
  @media (max-width:700px) {
    .filter-floating {
      top: auto;
      bottom: 20px;
      flex-wrap: nowrap;
      justify-content: space-between;
      width: calc(100% - 40px);
    }
    .filter-btn span {
      display: none; /* アイコンだけに */
    }
  }
</style>
</head>
<body>

<div id="map"></div>

<!-- 浮遊フィルターバー -->
<div class="filter-floating" id="filterBar">
  <div class="filter-btn active" data-genre="all">
    <div class="filter-icon" style="background:#fff"></div>
    <span>すべて</span>
  </div>
  <div class="filter-btn" data-genre="stage">
    <div class="filter-icon stage"></div>
    <span>ステージ</span>
  </div>
  <div class="filter-btn" data-genre="food">
    <div class="filter-icon food"></div>
    <span>模擬店</span>
  </div>
  <div class="filter-btn" data-genre="indoor">
    <div class="filter-icon indoor"></div>
    <span>屋内</span>
  </div>
  <div class="filter-btn" data-genre="cafe">
    <div class="filter-icon cafe"></div>
    <span>カフェ</span>
  </div>
</div>

<script>
  /* ------------------
      MAP INIT
  ------------------ */
  const map = L.map('map', {
    zoomControl: false,  // UIもオシャレにするため非表示
  }).setView([35.025, 135.780], 16);

  // シンプル & 洗練された地図タイル
  L.tileLayer('https://tile.jawg.io/jawg-dark/{z}/{x}/{y}{r}.png?access-token=YOUR_TOKEN', {
    attribution: '',
  }).addTo(map);

  /* ------------------
      マーカー定義
  ------------------ */
  const places = [
    { name: 'ステージA', lat: 35.026, lng: 135.781, genre: 'stage' },
    { name: '模擬店B', lat: 35.0245, lng: 135.779, genre: 'food' },
    { name: '屋内企画C', lat: 35.0255, lng: 135.782, genre: 'indoor' },
    { name: 'カフェD', lat: 35.025, lng: 135.778, genre: 'cafe' },
  ];

  const colorMap = {
    stage: '#ff6b6b',
    food: '#6bff8f',
    indoor: '#6bbaff',
    cafe: '#ffb86b'
  };

  const markers = [];

  places.forEach(p => {
    const m = L.circleMarker([p.lat, p.lng], {
      radius: 10,
      fillColor: colorMap[p.genre],
      color: '#000',
      fillOpacity: 0.9,
      weight: 1,
    })
    .addTo(map)
    .bindPopup(`
      <div class="popup-card">
        <div class="popup-card-title">${p.name}</div>
        ジャンル：${p.genre}
      </div>
    `);

    m.genre = p.genre;
    markers.push(m);
  });

  /* ------------------
      FILTER UI
  ------------------ */
  const filterBar = document.getElementById('filterBar');
  filterBar.addEventListener('click', e => {
    const btn = e.target.closest('.filter-btn');
    if (!btn) return;

    const genre = btn.getAttribute('data-genre');

    // active切替
    document.querySelectorAll('.filter-btn').forEach(b =>
      b.classList.remove('active')
    );
    btn.classList.add('active');

    // マーカー表示切替
    markers.forEach(m => {
      if (genre === 'all' || m.genre === genre) {
        map.addLayer(m);
      } else {
        map.removeLayer(m);
      }
    });
  });
</script>

</body>
</html>

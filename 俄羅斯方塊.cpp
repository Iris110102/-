<!DOCTYPE html>
<html lang="zh-TW">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
<title>俄羅斯方塊</title>
<style>
  * {
    box-sizing: border-box;
    user-select: none;
    -webkit-user-select: none;
  }
  body {
    background-color: #121212;
    color: #ffffff;
    font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif;
    display: flex;
    flex-direction: column;
    align-items: center;
    justify-content: center;
    margin: 0;
    min-height: 100vh;
    touch-action: manipulation;
  }
  h1 {
    font-size: 22px;
    margin: 0 0 12px 0;
    letter-spacing: 2px;
  }
  #board {
    display: grid;
    grid-template-columns: repeat(15, 22px);
    grid-template-rows: repeat(10, 22px);
    gap: 2px;
    background-color: #1e1e2e;
    padding: 8px;
    border-radius: 10px;
    box-shadow: 0 8px 24px rgba(0, 0, 0, 0.5);
  }
  .cell {
    width: 22px;
    height: 22px;
    display: flex;
    align-items: center;
    justify-content: center;
    font-size: 14px;
    font-weight: bold;
    border-radius: 3px;
  }
  .wall {
    background-color: #2a2a3c;
    color: #888ea8;
  }
  .empty {
    background-color: #161622;
  }
  .block {
    background-color: #00d2d3;
    box-shadow: inset 0 0 4px rgba(255, 255, 255, 0.5);
  }
  .controls {
    margin-top: 20px;
    display: grid;
    grid-template-columns: repeat(3, 88px);
    gap: 12px;
  }
  button {
    padding: 16px 0;
    font-size: 18px;
    font-weight: bold;
    border: none;
    border-radius: 12px;
    background-color: #ff6b6b;
    color: white;
    cursor: pointer;
    box-shadow: 0 4px 0 #c0392b;
    transition: transform 0.05s;
  }
  button:active {
    transform: translateY(4px);
    box-shadow: none;
  }
  #downBtn {
    grid-column: span 3;
    background-color: #1dd1a1;
    box-shadow: 0 4px 0 #10ac84;
  }
  #restartBtn {
    grid-column: span 3;
    background-color: #5f27cd;
    box-shadow: 0 4px 0 #341f97;
    padding: 12px 0;
    font-size: 16px;
    margin-top: 4px;
  }
</style>
</head>
<body>

  <h1>俄羅斯方塊</h1>
  <div id="board"></div>

  <div class="controls">
    <button onclick="moveLeft()">⬅️ 左移</button>
    <button onclick="rotateBlock()">🔄 旋轉</button>
    <button onclick="moveRight()">➡️ 右移</button>
    <button id="downBtn" onclick="moveDown()">⬇️ 加速往下</button>
    <button id="restartBtn" onclick="initGame()">重新開始</button>
  </div>

<script>
  // 完全對應你的四維陣列 b[4][4][3][3]
  const b = [
    [[ ['*','*','*'],[' ','*',' '],[' ',' ',' '] ],
     [ [' ',' ','*'],[' ','*','*'],[' ',' ','*'] ],
     [ [' ',' ',' '],[' ','*',' '],['*','*','*'] ],
     [ ['*',' ',' '],['*','*',' '],['*',' ',' '] ]],

    [[ ['*','*','*'],[' ',' ','*'],[' ',' ',' '] ],
     [ [' ',' ','*'],[' ',' ','*'],[' ','*','*'] ],
     [ [' ',' ',' '],['*',' ',' '],['*','*','*'] ],
     [ ['*','*',' '],['*',' ',' '],['*',' ',' '] ]],

    [[ ['*','*','*'],[' ',' ',' '],[' ',' ',' '] ],
     [ [' ',' ','*'],[' ',' ','*'],[' ',' ','*'] ],
     [ [' ',' ',' '],[' ',' ',' '],['*','*','*'] ],
     [ ['*',' ',' '],['*',' ',' '],['*',' ',' '] ]],

    [[ ['*','*','*'],['*',' ','*'],[' ',' ',' '] ],
     [ [' ','*','*'],[' ',' ','*'],[' ','*','*'] ],
     [ [' ',' ',' '],['*',' ','*'],['*','*','*'] ],
     [ ['*','*',' '],['*',' ',' '],['*','*',' '] ]]
  ];

  let a = [];
  let n = 0, m = 0, x = 0, y = 6;
  let end = false;
  let timer = null;

  // 初始化地圖與遊戲
  function initGame() {
    a = [
      ['|',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','|'],
      ['|',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','|'],
      ['|',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','|'],
      ['|',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','|'],
      ['|',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','|'],
      ['|',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','|'],
      ['|',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','|'],
      ['|',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','|'],
      ['|',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','|'],
      ['|','_','_','_','_','_','_','_','_','_','_','_','_','_','|']
    ];
    end = false;
    spawnBlock();
    if (timer) clearInterval(timer);
    timer = setInterval(moveDown, 600); // 每 0.6 秒自動往下掉一格
    draw();
  }

  // 產生新方塊
  function spawnBlock() {
    n = Math.floor(Math.random() * 4);
    m = 0;
    x = 0;
    y = 6;

    // 檢查最頂端是否已滿（對應你的 a[0][i] != ' ' 結束條件）
    for (let i = 1; i < 14; i++) {
      if (a[0][i] !== ' ') {
        end = true;
      }
    }
    // 檢查新方塊一出生是否直接撞到既有方塊
    for (let i = 0; i < 3; i++) {
      for (let j = 0; j < 3; j++) {
        if (b[n][m][i][j] === '*' && a[i + x][j + y] === '*') {
          end = true;
        }
      }
    }

    if (end) {
      clearInterval(timer);
      draw();
      setTimeout(() => alert("遊戲結束！點擊「重新開始」再玩一局"), 100);
    }
  }

  // 繪製 10x15 畫面
  function draw() {
    const board = document.getElementById('board');
    board.innerHTML = '';
    for (let i = 0; i < 10; i++) {
      for (let j = 0; j < 15; j++) {
        const cell = document.createElement('div');
        cell.className = 'cell ';
        const isCurrent = (!end && i >= x && i < x + 3 && j >= y && j < y + 3 && b[n][m][i - x][j - y] === '*');
        if (isCurrent || a[i][j] === '*') {
          cell.className += 'block';
        } else if (a[i][j] === '|' || a[i][j] === '_') {
          cell.className += 'wall';
          cell.innerText = a[i][j];
        } else {
          cell.className += 'empty';
        }
        board.appendChild(cell);
      }
    }
  }

  // 按 a / 左移按鈕
  function moveLeft() {
    if (end) return;
    let left = true;
    for (let i = 0; i < 3; i++) {
      for (let j = 0; j < 3; j++) {
        if (b[n][m][i][j] === '*') {
          if (j + y - 1 <= 0 || a[i + x][j + y - 1] === '*') {
            left = false;
          }
        }
      }
    }
    if (left) {
      y--;
      draw();
    }
  }

  // 按 d / 右移按鈕
  function moveRight() {
    if (end) return;
    let right = true;
    for (let i = 0; i < 3; i++) {
      for (let j = 0; j < 3; j++) {
        if (b[n][m][i][j] === '*') {
          if (j + y + 1 >= 14 || a[i + x][j + y + 1] === '*') {
            right = false;
          }
        }
      }
    }
    if (right) {
      y++;
      draw();
    }
  }

  // 按 w / 旋轉按鈕
  function rotateBlock() {
    if (end) return;
    const next = (1 + m) % 4;
    let canturn = true;
    for (let i = 0; i < 3; i++) {
      for (let j = 0; j < 3; j++) {
        if (b[n][next][i][j] === '*') {
          if (i + x >= 9 || j + y <= 0 || j + y >= 14 || a[i + x][j + y] === '*') {
            canturn = false;
          }
        }
      }
    }
    if (canturn) {
      m = next;
      draw();
    }
  }

  // 自動掉落 / 加速往下按鈕
  function moveDown() {
    if (end) return;
    let down = true;
    for (let i = 0; i < 3; i++) {
      for (let j = 0; j < 3; j++) {
        if (b[n][m][i][j] === '*') {
          if (i + x + 1 >= 9 || a[i + x + 1][j + y] === '*') {
            down = false;
          }
        }
      }
    }

    if (down) {
      x++;
    } else {
      // 落地固定
      for (let i = 0; i < 3; i++) {
        for (let j = 0; j < 3; j++) {
          if (b[n][m][i][j] === '*') {
            a[i + x][j + y] = '*';
          }
        }
      }
      // 檢查消行（保留你的 count 與 i++ 邏輯）
      let count = 0;
      for (let i = 8; i >= 1; i--) {
        for (let j = 1; j < 14; j++) {
          if (a[i][j] === '*') {
            count++;
          }
        }
        if (count === 13) {
          for (let k = i; k >= 1; k--) {
            for (let j = 1; j < 14; j++) {
              a[k][j] = a[k - 1][j];
            }
          }
          for (let j = 1; j < 14; j++) {
            a[0][j] = ' ';
          }
          i++;
        }
        count = 0;
      }
      spawnBlock();
    }
    draw();
  }

  // 電腦版鍵盤支援
  document.addEventListener('keydown', (e) => {
    if (e.key === 'a' || e.key === 'A' || e.key === 'ArrowLeft') moveLeft();
    if (e.key === 'd' || e.key === 'D' || e.key === 'ArrowRight') moveRight();
    if (e.key === 'w' || e.key === 'W' || e.key === 'ArrowUp') rotateBlock();
    if (e.key === 's' || e.key === 'S' || e.key === 'ArrowDown') moveDown();
  });

  initGame();
</script>
</body>
</html>

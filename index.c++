const colors = ["red", "green", "blue", "yellow"];
const numbers = [0,1,2,3,4,5,6,7,8,9];

let deck = [];
let playerCards = [];
let computerCards = [];
let topCard = null;

// Create deck
function createDeck() {
  deck = [];
  for (let color of colors) {
    for (let num of numbers) {
      deck.push({ color, num });
    }
  }
  deck.sort(() => Math.random() - 0.5);
}

// Deal cards
function dealCards() {
  for (let i = 0; i < 5; i++) {
    playerCards.push(deck.pop());
    computerCards.push(deck.pop());
  }
  topCard = deck.pop();
}

// Render cards
function render() {
  document.getElementById("top-card").innerHTML =
    `Top Card: <span class="card ${topCard.color}">${topCard.num}</span>`;

  let playerDiv = document.getElementById("player-cards");
  playerDiv.innerHTML = "";

  playerCards.forEach((card, index) => {
    let div = document.createElement("div");
    div.className = `card ${card.color}`;
    div.innerText = card.num;
    div.onclick = () => playCard(index);
    playerDiv.appendChild(div);
  });

  let compDiv = document.getElementById("computer-cards");
  compDiv.innerHTML = "Cards: " + computerCards.length;
}

// Play card
function playCard(index) {
  let card = playerCards[index];

  if (card.color === topCard.color || card.num === topCard.num) {
    topCard = card;
    playerCards.splice(index, 1);
    computerTurn();
  } else {
    alert("Invalid move!");
  }

  checkWinner();
  render();
}

// Draw card
function drawCard() {
  playerCards.push(deck.pop());
  computerTurn();
  render();
}

// Computer turn
function computerTurn() {
  for (let i = 0; i < computerCards.length; i++) {
    let card = computerCards[i];
    if (card.color === topCard.color || card.num === topCard.num) {
      topCard = card;
      computerCards.splice(i, 1);
      return;
    }
  }
  computerCards.push(deck.pop());
}

// Check winner
function checkWinner() {
  if (playerCards.length === 0) {
    alert("You Win!");
    location.reload();
  }
  if (computerCards.length === 0) {
    alert("Computer Wins!");
    location.reload();
  }
}

// Start game
createDeck();
dealCards();
render();
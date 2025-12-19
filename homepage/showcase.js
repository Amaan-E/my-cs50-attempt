// Hello
const input = document.querySelector("input");
const btn = document.querySelector("button");

function Notify() {
    let promise = Notification.requestPermission();
    const hello = new Notification(`Hello ${input.value}`);
}

btn.addEventListener("click", Notify);
input.addEventListener("keydown", (e) => {
    if (e.key == "Enter") {
        Notify();
    }
});

// canvas
const canvas = document.querySelector('canvas');
const ctx = canvas.getContext('2d');

function DrawCircle(x, y, size) {
    ctx.fillStyle = 'white';
    ctx.fillRect(0, 0, canvas.width, canvas.height);

    ctx.beginPath();
    ctx.fillStyle = 'black';
    ctx.arc(x, y, size, 0, 2 * Math.PI);
    ctx.fill();
}

let x = 50;
let y = 50;
const size = 30;

DrawCircle(x, y, size);

canvas.addEventListener("keydown", (e) => {
    if (y <= 0) {
        y = 0;
    } else if (y > canvas.height) {
        y = canvas.height;
    }
    if (x <= 0) {
        x = 0;
    } else if (x > canvas.width) {
        x = canvas.width;
    }
    if (e.key === 'd') {
        DrawCircle(x++, y, size);
    } else if (e.key == 'w') {
        DrawCircle(x, y--, size);
    } else if (e.key == 's') {
        DrawCircle(x, y++, size);
    } else if (e.key == 'a') {
        DrawCircle(x--, y, size);
    }
})

// facts

const randomFacts = [
    "Honey never spoils. Archaeologists have found pots of honey in ancient Egyptian tombs that are over 3,000 years old and still perfectly edible.",
    "Octopuses have three hearts. Two pump blood to the gills, and one pumps it to the rest of the body.",
    "Bananas are berries, but strawberries aren’t. Botanically, bananas qualify as berries, while strawberries do not.",
    "A day on Venus is longer than its year. Venus takes about 243 Earth days to rotate once but only 225 Earth days to orbit the Sun.",
    "Sharks have been around longer than trees. Sharks have existed for over 400 million years, while the first trees appeared about 350 million years ago.",
    "Humans share about 60% of their DNA with bananas. Despite being very different, many basic biological processes are shared.",
    "Wombat poop is cube-shaped. This unique shape helps prevent the poop from rolling away and marks their territory.",
    "The Eiffel Tower can be 15 cm taller during the summer. Heat causes the metal to expand, making the tower grow slightly.",
    "There are more stars in the universe than grains of sand on all the Earth’s beaches.",
    "Sloths can hold their breath longer than dolphins. They can slow their heart rate and hold their breath for up to 40 minutes underwater.",
    "Butterflies taste with their feet. Their taste sensors are located on their feet to help them find suitable plants.",
    "The shortest war in history lasted 38 minutes. It was between Britain and Zanzibar on August 27, 1896.",
    "A group of flamingos is called a 'flamboyance.'",
    "The inventor of the Pringles can is buried in one. Fred Baur’s family honored his request to bury part of him in a Pringles can.",
    "Shakespeare invented over 1,700 words. Many common English words were first recorded in his plays."
];

const factgen = document.querySelector("#fact");
const facts = document.querySelector(".facts");
const currentfact = document.createElement("p");
facts.appendChild(currentfact);
factgen.addEventListener("click", () => {
    currentfact.textContent = `${randomFacts[Math.floor(Math.random() * (randomFacts.length - 1))]}`;
});

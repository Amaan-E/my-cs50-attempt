const navitem = document.querySelectorAll(".nav-link");
for (const nav of navitem) {
    nav.addEventListener("click", () => {
        for (const n of navitem) {
            n.classList.remove("active");
        }
        nav.classList.add("active");
    });
}

const listitem = document.querySelectorAll(".list-group-item");
for (const list of listitem) {
    list.addEventListener("click", () => {
        for (const n of listitem) {
            n.classList.remove("active");
            // n.removeAttribute("ariac")
        }
        // document.createElement("aria-current");

        list.classList.add("active");

        const link = list.querySelector("a");
        link.click();
    });
}


// const search = document.querySelector(".form-control");
// const btn = document.querySelector(".btn");
// const wiki = document.querySelector(".wiki");
// const text = wiki.childNodes;


// btn.addEventListener("click" || ("keydown" == "enter"), () => {
//   const value = search.value;
//   for (const node of text) {
//     if (node.nodeType === Node.TEXT_NODE) {
//       if (node.textContent.includes(value)) { // it’s usually better to use includes instead of === to allow for partial matches.
//         const found = document.createElement("span");
//         found.textContent = `${node.textContent}`;
//         found.classList.add("hightlight");
//         node.parentNode.replaceChild(found, node);
//         break;
//       }
//     }
//   }
// });

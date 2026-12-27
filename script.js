
// ==================================
// 1. MOBILE NAVIGATION
// ==================================

const navLinks = document.querySelector(".nav-links");

const menuButton = document.createElement("button");

menuButton.textContent = "☰";
menuButton.className = "menu-toggle";
menuButton.setAttribute("aria-label", "Toggle navigation");
menuButton.setAttribute("aria-expanded", "false");

const navbar = document.querySelector(".navbar");

navbar.appendChild(menuButton);

menuButton.addEventListener("click", () => {

    const isOpen = navLinks.classList.toggle("active");

    menuButton.textContent = isOpen ? "✕" : "☰";

    menuButton.setAttribute("aria-expanded", isOpen);

});

// Close menu after clicking a navigation link

document.querySelectorAll(".nav-links a").forEach(link => {

    link.addEventListener("click", () => {

        navLinks.classList.remove("active");

        menuButton.textContent = "☰";

        menuButton.setAttribute("aria-expanded", "false");

    });

});


// ==================================
// 2. AUTOMATIC COPYRIGHT YEAR
// ==================================

const footer = document.querySelector("footer");

const copyright = footer.querySelector("p");

copyright.textContent =
    `© ${new Date().getFullYear()} Jochebed Yaa Dufie Ofori.`;


// ==================================
// 3. SCROLL REVEAL ANIMATION
// ==================================

const sections = document.querySelectorAll(".section");

const observer = new IntersectionObserver((entries) => {

    entries.forEach(entry => {

        if (entry.isIntersecting) {

            entry.target.classList.add("visible");

            observer.unobserve(entry.target);

        }

    });

}, {
    threshold: 0.15
});

sections.forEach(section => {

    section.classList.add("reveal");

    observer.observe(section);

});


// ==================================
// 4. CURRENT YEAR IN CONSOLE
// ==================================

console.log("Welcome to Jochebed's portfolio!");

console.log("Website successfully loaded.");

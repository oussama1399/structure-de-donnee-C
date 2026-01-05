document.addEventListener('DOMContentLoaded', () => {
    console.log("Page de syntaxe C chargée.");

    // Ajoute une classe pour une petite animation d'entrée
    document.body.classList.add('loaded');

    // Effet interactif sur les sections
    const sections = document.querySelectorAll('main section');
    sections.forEach(section => {
        section.addEventListener('mouseenter', () => {
            section.style.borderColor = '#3498db';
        });
        section.addEventListener('mouseleave', () => {
            section.style.borderColor = 'transparent';
        });
    });
});

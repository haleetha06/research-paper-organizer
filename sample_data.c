#include "sample_data.h"

void addSamplePapers(PaperDB* db) {
    // 1
    char authors1[][MAX_AUTHOR_LENGTH] = {"John Smith", "Alice Johnson"};
    char keywords1[][MAX_KEYWORD_LENGTH] = {"Machine Learning", "AI", "Neural Networks"};
    Paper* paper1 = createPaper("Advanced Machine Learning Techniques", authors1, 2, 2023, keywords1, 3);
    addPaperToDB(db, paper1);

    // 2
    char authors2[][MAX_AUTHOR_LENGTH] = {"Robert Brown"};
    char keywords2[][MAX_KEYWORD_LENGTH] = {"Quantum Computing", "Algorithms"};
    Paper* paper2 = createPaper("Quantum Algorithms for Optimization", authors2, 1, 2022, keywords2, 2);
    addPaperToDB(db, paper2);

    // 3
    char authors3[][MAX_AUTHOR_LENGTH] = {"Maria Garcia", "David Lee", "Sarah Wilson"};
    char keywords3[][MAX_KEYWORD_LENGTH] = {"Blockchain", "Security", "Cryptography"};
    Paper* paper3 = createPaper("Blockchain Security Protocols", authors3, 3, 2023, keywords3, 3);
    addPaperToDB(db, paper3);

    // 4
    char authors4[][MAX_AUTHOR_LENGTH] = {"Michael Chen"};
    char keywords4[][MAX_KEYWORD_LENGTH] = {"Data Science", "Big Data", "Analytics"};
    Paper* paper4 = createPaper("Big Data Analytics in Healthcare", authors4, 1, 2021, keywords4, 3);
    addPaperToDB(db, paper4);

    // 5
    char authors5[][MAX_AUTHOR_LENGTH] = {"Emily Davis", "James Miller"};
    char keywords5[][MAX_KEYWORD_LENGTH] = {"Computer Vision", "Image Processing"};
    Paper* paper5 = createPaper("Deep Learning for Computer Vision", authors5, 2, 2022, keywords5, 2);
    addPaperToDB(db, paper5);

    // 6
    char authors6[][MAX_AUTHOR_LENGTH] = {"Thomas Anderson"};
    char keywords6[][MAX_KEYWORD_LENGTH] = {"IoT", "Wireless Networks", "Sensors"};
    Paper* paper6 = createPaper("IoT Security Challenges", authors6, 1, 2020, keywords6, 3);
    addPaperToDB(db, paper6);

    // 7
    char authors7[][MAX_AUTHOR_LENGTH] = {"Jennifer Lopez", "Kevin White"};
    char keywords7[][MAX_KEYWORD_LENGTH] = {"Cloud Computing", "Distributed Systems"};
    Paper* paper7 = createPaper("Cloud Native Applications", authors7, 2, 2023, keywords7, 2);
    addPaperToDB(db, paper7);

    // 8
    char authors8[][MAX_AUTHOR_LENGTH] = {"Daniel Kim", "Lisa Wang"};
    char keywords8[][MAX_KEYWORD_LENGTH] = {"Natural Language Processing", "NLP"};
    Paper* paper8 = createPaper("Transformer Models for NLP", authors8, 2, 2021, keywords8, 2);
    addPaperToDB(db, paper8);

    // 9
    char authors9[][MAX_AUTHOR_LENGTH] = {"Paul Taylor"};
    char keywords9[][MAX_KEYWORD_LENGTH] = {"Cybersecurity", "Network Security"};
    Paper* paper9 = createPaper("Advanced Cybersecurity Techniques", authors9, 1, 2022, keywords9, 2);
    addPaperToDB(db, paper9);

    // 10
    char authors10[][MAX_AUTHOR_LENGTH] = {"Sophia Martinez", "Carlos Rodriguez"};
    char keywords10[][MAX_KEYWORD_LENGTH] = {"Robotics", "Automation", "AI"};
    Paper* paper10 = createPaper("AI in Industrial Robotics", authors10, 2, 2023, keywords10, 3);
    addPaperToDB(db, paper10);

    // Continue with more sample papers up to 50...
    // (I'll add a few more to show the pattern, but you can add all 50)

    // 11
    char authors11[][MAX_AUTHOR_LENGTH] = {"Hannah Moore", "Dr. Ravi Patel"};
    char keywords11[][MAX_KEYWORD_LENGTH] = {"Genomics", "Sequencing", "Bioinformatics"};
    Paper* paper11 = createPaper("Whole-Genome Sequencing in Rare Diseases", authors11, 2, 2021, keywords11, 3);
    addPaperToDB(db, paper11);

    // 12
    char authors12[][MAX_AUTHOR_LENGTH] = {"Oliver Scott"};
    char keywords12[][MAX_KEYWORD_LENGTH] = {"Neuroscience", "fMRI", "Cognition"};
    Paper* paper12 = createPaper("fMRI Markers of Cognitive Flexibility", authors12, 1, 2020, keywords12, 3);
    addPaperToDB(db, paper12);

    // 13
    char authors13[][MAX_AUTHOR_LENGTH] = {"Nathan Clark", "Priya Sharma"};
    char keywords13[][MAX_KEYWORD_LENGTH] = {"Astrophysics", "Exoplanets", "Observations"};
    Paper* paper13 = createPaper("Transit Photometry of Habitable Zone Exoplanets", authors13, 2, 2019, keywords13, 3);
    addPaperToDB(db, paper13);

    // 14
    char authors14[][MAX_AUTHOR_LENGTH] = {"Zara Khan", "Omar Ali"};
    char keywords14[][MAX_KEYWORD_LENGTH] = {"Nanomaterials", "Catalysis"};
    Paper* paper14 = createPaper("Nanocatalysts for Green Chemical Synthesis", authors14, 2, 2022, keywords14, 2);
    addPaperToDB(db, paper14);

    // 15
    char authors15[][MAX_AUTHOR_LENGTH] = {"Peter Hall"};
    char keywords15[][MAX_KEYWORD_LENGTH] = {"Climate Change", "Modeling"};
    Paper* paper15 = createPaper("Regional Climate Modeling for Flood Risk", authors15, 1, 2020, keywords15, 2);
    addPaperToDB(db, paper15);

    // 16 - Biology / Ecology
    char authors16[][MAX_AUTHOR_LENGTH] = {"Chloe Young", "Ethan Turner"};
    char keywords16[][MAX_KEYWORD_LENGTH] = {"Ecology", "Biodiversity", "Conservation"};
    Paper* paper16 = createPaper("Habitat Fragmentation and Species Loss", authors16, 2, 2018, keywords16, 3);
    addPaperToDB(db, paper16);

    // 17 - Psychology
    char authors17[][MAX_AUTHOR_LENGTH] = {"Lucas Walker"};
    char keywords17[][MAX_KEYWORD_LENGTH] = {"Psychology", "Behavior", "Cognitive"};
    Paper* paper17 = createPaper("Cognitive Biases in Decision Making", authors17, 1, 2019, keywords17, 3);
    addPaperToDB(db, paper17);

    // 18 - Public Health / Epidemiology
    char authors18[][MAX_AUTHOR_LENGTH] = {"Amelia Thomas", "George Evans"};
    char keywords18[][MAX_KEYWORD_LENGTH] = {"Epidemiology", "Public Health", "Pandemic"};
    Paper* paper18 = createPaper("Population-Level Responses to Respiratory Outbreaks", authors18, 2, 2021, keywords18, 3);
    addPaperToDB(db, paper18);

    // 19 - Economics
    char authors19[][MAX_AUTHOR_LENGTH] = {"David Wright"};
    char keywords19[][MAX_KEYWORD_LENGTH] = {"Economics", "Trade", "Development"};
    Paper* paper19 = createPaper("Trade Policy and Emerging Economies", authors19, 1, 2017, keywords19, 3);
    addPaperToDB(db, paper19);

    // 20 - Education
    char authors20[][MAX_AUTHOR_LENGTH] = {"Grace Hill"};
    char keywords20[][MAX_KEYWORD_LENGTH] = {"Education", "Pedagogy", "Assessment"};
    Paper* paper20 = createPaper("Formative Assessment Strategies in Higher Education", authors20, 1, 2020, keywords20, 3);
    addPaperToDB(db, paper20);

    // 21 - Civil Engineering
    char authors21[][MAX_AUTHOR_LENGTH] = {"Samuel Green", "A. K. Mehta"};
    char keywords21[][MAX_KEYWORD_LENGTH] = {"Structural Engineering", "Seismic"};
    Paper* paper21 = createPaper("Seismic-Resilient Design of Urban Bridges", authors21, 2, 2019, keywords21, 2);
    addPaperToDB(db, paper21);

    // 22 - Mechanical Engineering
    char authors22[][MAX_AUTHOR_LENGTH] = {"Victoria Allen", "Ryan Harris"};
    char keywords22[][MAX_KEYWORD_LENGTH] = {"Thermodynamics", "Heat Transfer"};
    Paper* paper22 = createPaper("Enhanced Heat Exchangers for Industrial Use", authors22, 2, 2018, keywords22, 2);
    addPaperToDB(db, paper22);

    // 23 - Materials Science
    char authors23[][MAX_AUTHOR_LENGTH] = {"Jack Robinson"};
    char keywords23[][MAX_KEYWORD_LENGTH] = {"Composite Materials", "Aerospace"};
    Paper* paper23 = createPaper("Lightweight Composites for Aerospace Structures", authors23, 1, 2021, keywords23, 2);
    addPaperToDB(db, paper23);

    // 24 - Marine Biology
    char authors24[][MAX_AUTHOR_LENGTH] = {"Ella Walker", "Henry Lewis"};
    char keywords24[][MAX_KEYWORD_LENGTH] = {"Marine Biology", "Coral Reefs"};
    Paper* paper24 = createPaper("Coral Bleaching Patterns and Ocean Acidification", authors24, 2, 2020, keywords24, 2);
    addPaperToDB(db, paper24);

    // 25 - Agriculture / Food Science
    char authors25[][MAX_AUTHOR_LENGTH] = {"Isabella King"};
    char keywords25[][MAX_KEYWORD_LENGTH] = {"Agriculture", "Soil Science"};
    Paper* paper25 = createPaper("Soil Health Indicators for Sustainable Farming", authors25, 1, 2019, keywords25, 2);
    addPaperToDB(db, paper25);

    // 26 - Finance
    char authors26[][MAX_AUTHOR_LENGTH] = {"Mason Wright", "Sophia Scott"};
    char keywords26[][MAX_KEYWORD_LENGTH] = {"Finance", "Risk Management", "Derivatives"};
    Paper* paper26 = createPaper("Systemic Risk in Derivatives Markets", authors26, 2, 2022, keywords26, 3);
    addPaperToDB(db, paper26);

    // 27 - Urban Planning
    char authors27[][MAX_AUTHOR_LENGTH] = {"Liam Carter"};
    char keywords27[][MAX_KEYWORD_LENGTH] = {"Urban Planning", "Transport"};
    Paper* paper27 = createPaper("Multimodal Transport and Urban Livability", authors27, 1, 2020, keywords27, 2);
    addPaperToDB(db, paper27);

    // 28 - Materials / Nanotech
    char authors28[][MAX_AUTHOR_LENGTH] = {"Mia Turner"};
    char keywords28[][MAX_KEYWORD_LENGTH] = {"Nanotechnology", "Sensors"};
    Paper* paper28 = createPaper("Nanosensors for Biomedical Diagnostics", authors28, 1, 2023, keywords28, 2);
    addPaperToDB(db, paper28);

    // 29 - Renewable Energy
    char authors29[][MAX_AUTHOR_LENGTH] = {"Noah Baker", "Lily Parker"};
    char keywords29[][MAX_KEYWORD_LENGTH] = {"Renewable Energy", "Solar"};
    Paper* paper29 = createPaper("High-Efficiency Photovoltaics for Tropical Climates", authors29, 2, 2021, keywords29, 2);
    addPaperToDB(db, paper29);

    // 30 - Sociology
    char authors30[][MAX_AUTHOR_LENGTH] = {"James Hall"};
    char keywords30[][MAX_KEYWORD_LENGTH] = {"Sociology", "Inequality"};
    Paper* paper30 = createPaper("Urban Inequality and Housing Policy", authors30, 1, 2018, keywords30, 2);
    addPaperToDB(db, paper30);

    // 31 - Linguistics
    char authors31[][MAX_AUTHOR_LENGTH] = {"Ava Mitchell", "Ethan Ramirez"};
    char keywords31[][MAX_KEYWORD_LENGTH] = {"Linguistics", "Syntax"};
    Paper* paper31 = createPaper("Syntax Variation Across Dialects", authors31, 2, 2017, keywords31, 2);
    addPaperToDB(db, paper31);

    // 32 - Music Technology
    char authors32[][MAX_AUTHOR_LENGTH] = {"Harper Carter"};
    char keywords32[][MAX_KEYWORD_LENGTH] = {"Music", "Signal Processing"};
    Paper* paper32 = createPaper("Signal Processing Techniques for Music Analysis", authors32, 1, 2020, keywords32, 2);
    addPaperToDB(db, paper32);

    // 33 - Environmental Policy
    char authors33[][MAX_AUTHOR_LENGTH] = {"Evelyn Adams", "Logan Foster"};
    char keywords33[][MAX_KEYWORD_LENGTH] = {"Policy", "Climate Adaptation"};
    Paper* paper33 = createPaper("Policy Instruments for Coastal Adaptation", authors33, 2, 2022, keywords33, 2);
    addPaperToDB(db, paper33);

    // 34 - Health Informatics
    char authors34[][MAX_AUTHOR_LENGTH] = {"Benjamin Ramirez"};
    char keywords34[][MAX_KEYWORD_LENGTH] = {"Health Informatics", "EHR"};
    Paper* paper34 = createPaper("Interoperability Standards for Electronic Health Records", authors34, 1, 2019, keywords34, 2);
    addPaperToDB(db, paper34);

    // 35 - Ethics / Philosophy
    char authors35[][MAX_AUTHOR_LENGTH] = {"Charlotte King", "Sebastian Morris"};
    char keywords35[][MAX_KEYWORD_LENGTH] = {"Ethics", "AI Ethics"};
    Paper* paper35 = createPaper("Ethical Frameworks for Autonomous Systems", authors35, 2, 2021, keywords35, 2);
    addPaperToDB(db, paper35);

    // 36 - Transport Engineering
    char authors36[][MAX_AUTHOR_LENGTH] = {"Matthew Nelson"};
    char keywords36[][MAX_KEYWORD_LENGTH] = {"Transport", "Modeling"};
    Paper* paper36 = createPaper("Microsimulation Models for Urban Traffic", authors36, 1, 2018, keywords36, 2);
    addPaperToDB(db, paper36);

    // 37 - Biochemistry
    char authors37[][MAX_AUTHOR_LENGTH] = {"Victoria Phillips", "Daniel Morris"};
    char keywords37[][MAX_KEYWORD_LENGTH] = {"Biochemistry", "Proteomics"};
    Paper* paper37 = createPaper("Proteomic Signatures in Metabolic Disorders", authors37, 2, 2020, keywords37, 2);
    addPaperToDB(db, paper37);

    // 38 - Anthropology
    char authors38[][MAX_AUTHOR_LENGTH] = {"Jackson Hill"};
    char keywords38[][MAX_KEYWORD_LENGTH] = {"Anthropology", "Fieldwork"};
    Paper* paper38 = createPaper("Urban Ethnography: Methods and Insights", authors38, 1, 2016, keywords38, 2);
    addPaperToDB(db, paper38);

    // 39 - Water Resources
    char authors39[][MAX_AUTHOR_LENGTH] = {"Mila Brooks", "Elijah Ross"};
    char keywords39[][MAX_KEYWORD_LENGTH] = {"Hydrology", "Water Management"};
    Paper* paper39 = createPaper("Integrated Water Resource Management Practices", authors39, 2, 2019, keywords39, 2);
    addPaperToDB(db, paper39);

    // 40 - Human-Computer Interaction
    char authors40[][MAX_AUTHOR_LENGTH] = {"Scarlett Reed"};
    char keywords40[][MAX_KEYWORD_LENGTH] = {"HCI", "Usability"};
    Paper* paper40 = createPaper("Designing Accessible Interfaces for Older Adults", authors40, 1, 2021, keywords40, 2);
    addPaperToDB(db, paper40);

    // 41 - Biotechnology
    char authors41[][MAX_AUTHOR_LENGTH] = {"Leo Martinez", "Ella Brown"};
    char keywords41[][MAX_KEYWORD_LENGTH] = {"Biotech", "CRISPR"};
    Paper* paper41 = createPaper("CRISPR Applications in Crop Improvement", authors41, 2, 2022, keywords41, 2);
    addPaperToDB(db, paper41);

    // 42 - Astronomy / Instrumentation
    char authors42[][MAX_AUTHOR_LENGTH] = {"Aiden Rivera"};
    char keywords42[][MAX_KEYWORD_LENGTH] = {"Astronomy", "Instrumentation"};
    Paper* paper42 = createPaper("Next-Generation Detectors for Radio Astronomy", authors42, 1, 2020, keywords42, 2);
    addPaperToDB(db, paper42);

    // 43 - Defense / Systems Engineering
    char authors43[][MAX_AUTHOR_LENGTH] = {"Chloe Morris", "James Allen"};
    char keywords43[][MAX_KEYWORD_LENGTH] = {"Systems Engineering", "Resilience"};
    Paper* paper43 = createPaper("Resilient Systems for Critical Infrastructure", authors43, 2, 2019, keywords43, 2);
    addPaperToDB(db, paper43);

    // 44 - Pharmacology
    char authors44[][MAX_AUTHOR_LENGTH] = {"Henry Rogers"};
    char keywords44[][MAX_KEYWORD_LENGTH] = {"Pharmacology", "Drug Discovery"};
    Paper* paper44 = createPaper("Small-Molecule Screening for Antiviral Agents", authors44, 1, 2021, keywords44, 2);
    addPaperToDB(db, paper44);

    // 45 - Education Technology
    char authors45[][MAX_AUTHOR_LENGTH] = {"Luna Hughes", "Oliver Price"};
    char keywords45[][MAX_KEYWORD_LENGTH] = {"EdTech", "Adaptive Learning"};
    Paper* paper45 = createPaper("Adaptive Learning Platforms in Secondary Schools", authors45, 2, 2020, keywords45, 2);
    addPaperToDB(db, paper45);

    // 46 - Renewable Systems Engineering
    char authors46[][MAX_AUTHOR_LENGTH] = {"Eleanor Scott"};
    char keywords46[][MAX_KEYWORD_LENGTH] = {"Wind Energy", "Turbines"};
    Paper* paper46 = createPaper("Blade Design Optimization for Offshore Wind Turbines", authors46, 1, 2022, keywords46, 2);
    addPaperToDB(db, paper46);

    // 47 - Information Security
    char authors47[][MAX_AUTHOR_LENGTH] = {"Nathan Ward", "Sophie Bell"};
    char keywords47[][MAX_KEYWORD_LENGTH] = {"Threat Detection", "Malware"};
    Paper* paper47 = createPaper("Behavioral Analytics for Malware Detection", authors47, 2, 2021, keywords47, 2);
    addPaperToDB(db, paper47);

    // 48 - Behavioral Economics
    char authors48[][MAX_AUTHOR_LENGTH] = {"Ethan Foster"};
    char keywords48[][MAX_KEYWORD_LENGTH] = {"Behavioral Economics", "Nudges"};
    Paper* paper48 = createPaper("Nudging Financial Decisions for Savings Behavior", authors48, 1, 2018, keywords48, 2);
    addPaperToDB(db, paper48);

    // 49 - Personalized Medicine
    char authors49[][MAX_AUTHOR_LENGTH] = {"Aria Cox", "Leo Reed"};
    char keywords49[][MAX_KEYWORD_LENGTH] = {"Personalized Medicine", "Biomarkers"};
    Paper* paper49 = createPaper("Biomarker-Guided Therapies in Oncology", authors49, 2, 2023, keywords49, 2);
    addPaperToDB(db, paper49);

    // 50 - Environmental Engineering
    char authors50[][MAX_AUTHOR_LENGTH] = {"Sophia Ward"};
    char keywords50[][MAX_KEYWORD_LENGTH] = {"Sustainability", "Air Quality"};
    Paper* paper50 = createPaper("Urban Air Quality Monitoring and Mitigation", authors50, 1, 2020, keywords50, 2);
    addPaperToDB(db, paper50);
}
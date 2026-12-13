/* Illusion of Gaia hint checkpoints ("where do I go next?").
 *
 * One initializer per entry:
 *   {"stage_id", "CONDITIONS", "EN 1", "EN 2", "ES 1", "ES 2"},
 * The runtime shows the LAST entry whose conditions all hold, so entries run
 * from early game to late game. A stage's general entry has an id "NN_name";
 * a room or item refinement of that stage is "NN_name.detail" and sits right
 * after its general entry, before the next stage.
 *
 * Flags are GaiaLabs indices (Azarem/gaia-iog-baserom artifacts/flags.json).
 * Story order follows the GaiaLabs FL32 milestone presets (flag-presets.json)
 * and the Classic Games Paradise walkthrough; all wording here is our own.
 * Spanish place and item names are not checked against the Spanish ROM:
 * proper names stay in English, common nouns are translated.
 */

/* Game start: the opening lesson in the church (scene $08) is running. No condition. */
{"00_school", "", "Your school day is just starting. Sit through the lesson first.", "Stay in the church until class is over. Your friends will share their plans after.", "Empieza tu día de clase. Primero atiende la lección.", "Quédate en la iglesia hasta que acabe la clase. Luego tus amigos te dirán sus planes."},

/* Lesson over; the friends leave to meet at the seaside cave. Flag $010 sc_school_lesson_done, VERIFIED-RUNTIME (church-scoped meaning). */
{"01_after_class", "F:010", "Class is out. Your friends are meeting somewhere by the sea.", "Go down to the cave on the South Cape seashore and find your friends inside.", "Se acabó la clase. Tus amigos se reúnen junto al mar.", "Baja a la cueva de la orilla de South Cape y busca dentro a tus amigos."},

/* Arrived in the coastal cave. Flag $015 sc_cave_intro_seen, VERIFIED-RUNTIME. */
{"02_cave", "F:015", "Your friends are hanging out in this cave. Go say hello.", "Talk to Lance and Seth inside the seaside cave.", "Tus amigos están en esta cueva. Ve a saludarlos.", "Habla con Lance y Seth dentro de la cueva de la orilla."},

/* Erik brought the runaway-princess news; the friends now ask for the psychic show. Flag $016 sc_cave_kara_news_done, VERIFIED-RUNTIME. */
{"03_cave_show", "F:016", "Your friends want to see your psychic power in action.", "Face the statue in the cave and hold L or R to move it. Then talk to Lance about his cards.", "Tus amigos quieren ver tu poder psíquico en acción.", "Ponte frente a la estatua de la cueva y mantén L o R para moverla. Luego habla con Lance."},

/* Left the cave after dark. Flag $017 sc_cave_exit_dark_narration_seen, VERIFIED-RUNTIME. */
{"04_go_home", "F:017", "It's already dark. Time to head home.", "Go back into Will's house in South Cape.", "Ya es de noche. Es hora de volver a casa.", "Vuelve a la casa de Will en South Cape."},

/* A girl and her pig are in Will's house. Flag $03D sc_kara_intro_done, VERIFIED-RUNTIME. UNSURE: exact trigger of the next scene not traced; hint stays general. */
{"05_guest", "F:03D", "A girl and her pig are visiting your house.", "Talk with the girl and your grandparents in Will's house and see what happens.", "Una chica y su cerdito están de visita en tu casa.", "Habla con la chica y con tus abuelos en la casa de Will, a ver qué pasa."},

/* The girl said she is King Edward's daughter, Kara; the soldier scene is over. Flag $01B sc_kara_soldier_scene_done, VERIFIED-RUNTIME. */
{"06_after_soldier", "F:01B", "So that girl was Princess Kara! Talk it over with your family.", "Talk to Bill and Lola in Will's house until dinner is ready.", "¡Esa chica era la princesa Kara! Háblalo con tu familia.", "Habla con Bill y Lola en la casa de Will hasta que esté lista la cena."},

/* Lola invited Will to dinner upstairs. Flag $03E sc_dinner_invited, VERIFIED-RUNTIME. */
{"07_dinner", "F:03E", "Dinner is ready upstairs.", "Follow Bill and Lola up the stairs in Will's house to eat.", "La cena está lista arriba.", "Sube la escalera de la casa de Will detrás de Bill y Lola para cenar."},

/* The next morning; Lola gives the letter and Lola's Melody (item $09). Flag $01D sc_morning_narration_seen, VERIFIED-RUNTIME. */
{"08_morning", "F:01D", "It's a new day. See what your family has to say.", "Talk to Lola in Will's house. She has a letter and a song for you.", "Es un nuevo día. Mira qué te dice tu familia.", "Habla con Lola en la casa de Will. Tiene una carta y una canción para ti."},

/* Lola's Melody learned; the gate guard now lets Will go to the castle. Flag $035 sc_lola_melody_learned, VERIFIED-RUNTIME. */
{"09_summons", "F:035", "King Edward has summoned you to his castle.", "Talk to the guard at the town gate, then pick Edward's Castle on the world map.", "El rey Edward te ha llamado a su castillo.", "Habla con el guardia de la salida del pueblo y elige el castillo de Edward en el mapa."},

/* Letter shown to the castle entrance guard. Flag $03F ec_entrance_letter_shown, VERIFIED-RUNTIME. */
{"10_castle", "F:03F", "You're in the castle. Look around before you see the king.", "Visit Princess Kara in her room on the top floor. After that, the way to the king opens.", "Estás en el castillo. Explóralo antes de ver al rey.", "Visita a la princesa Kara en su cuarto del último piso. Después se abrirá el paso hacia el rey."},

/* Met Kara; the stair guard steps aside. Flag $019 ec_castle_kara_meeting_done, VERIFIED-STATIC. */
{"11_king", "F:019", "Now the king is ready to see you.", "Climb the stairs the guard was blocking and speak with King Edward.", "Ahora el rey está listo para recibirte.", "Sube la escalera que vigilaba el guardia y habla con el rey Edward."},

/* Throne-room audience over; Will is in the prison cell. Flag $021 ec_throne_room_done, VERIFIED-RUNTIME. */
{"12_prison", "F:021", "You've been thrown in a cell. Don't give up: look around.", "Examine everything in the cell and get some rest. If something shines out of reach, pull it with your power.", "Te han encerrado en una celda. No te rindas: mira a tu alrededor.", "Examina todo en la celda y descansa. Si algo brilla fuera de tu alcance, atráelo con tu poder."},

/* Refinement: holding the Prison Key (item $02), cell door still shut. Flags $023 ec_prison_key_taken VERIFIED-STATIC, $024 ec_prison_cell_door_unlocked VERIFIED-RUNTIME. */
{"12_prison.key", "F:023 !F:024", "You have the Prison Key now.", "Open the inventory, equip the Prison Key, then use it while facing the cell door.", "Ya tienes la llave de la prisión.", "Abre el inventario, equipa la llave de la prisión y úsala frente a la puerta de la celda."},

/* Cell door open; the aqueduct below the castle is next. Flag $024 ec_prison_cell_door_unlocked, VERIFIED-RUNTIME. */
{"13_aqueduct", "F:024", "You're out of the cell. Find a way out of the castle's depths.", "Head south into the underground canals and follow them. Beating every enemy in a room makes you stronger.", "Has salido de la celda. Busca la salida de los sótanos del castillo.", "Ve al sur por los canales. Vencer a todos los enemigos de una sala te hace más fuerte."},

/* Refinement: the voice in the lockway (scene $0E) has spoken; Lilly not yet met at the exit. Flag $0DE ec_aqueduct_lockway_lilly_seen VERIFIED-STATIC; $03A VERIFIED-STATIC. UNSURE: that $0DE is the flower-and-song moment is read from the guide. */
{"13_aqueduct.song", "F:0DE !F:03A S:0C-13", "A voice asked you for a song.", "Play Lola's Melody by the flower, then hit the switch in time. Can't reach one? Find a Dark Space.", "Una voz te pidió una canción.", "Toca la melodía de Lola junto a la flor y golpea el interruptor a tiempo. ¿No llegas? Busca un Dark Space."},

/* Refinement: Freedan's statue used once; still in the aqueduct. Flag $0F7 sys_freedan_statue_first_used, VERIFIED-STATIC. */
{"13_aqueduct.freedan", "F:0F7 !F:03A S:0C-13", "As Freedan you can reach much farther.", "Go back to the switch Will couldn't reach and strike it as Freedan, then keep heading for the exit.", "Como Freedan llegas mucho más lejos.", "Vuelve al interruptor que Will no alcanzaba, golpéalo como Freedan y sigue hacia la salida."},

/* Out of the aqueduct; Lilly introduced herself. Kara had begged to be taken away. Flag $03A ec_aqueduct_exit_lilly_met, VERIFIED-STATIC. */
{"14_rescue_kara", "F:03A", "Kara begged you to take her away from here.", "Go up to Kara's room on the top floor, then do what she asks so you can slip out together.", "Kara te pidió que la sacaras de aquí.", "Sube al cuarto de Kara en el último piso y haz lo que te pida para escapar juntos."},

/* Left the castle with Kara. Flag $022 ec_castle_kara_escaped, VERIFIED-STATIC. */
{"15_home_again", "F:022", "You and Kara got away. Head home.", "Go to Will's house in South Cape and see what has happened there.", "Kara y tú habéis escapado. Vuelve a casa.", "Ve a la casa de Will en South Cape y mira qué ha pasado allí."},

/* Lilly is taking the party to Itory. Flag $026 sc_itory_trip_started, VERIFIED-RUNTIME. */
{"16_to_itory", "F:026", "Lilly is taking you to her village, Itory.", "Pick Itory on the world map. When Lilly asks for a song there, play Lola's Melody.", "Lilly te lleva a su aldea, Itory.", "Elige Itory en el mapa. Cuando Lilly te pida una canción, toca la melodía de Lola."},

/* Itory revealed; Lilly's arrival scene done. The Elder was calling (Lilly, aqueduct exit). Flag $02B it_village_lily_intro_done, VERIFIED-STATIC. */
{"17_itory", "F:02B", "Welcome to Itory. The Elder wants to see you.", "Visit the Dark Space north of the village, then look for the Elder hidden among the flowers.", "Bienvenido a Itory. El Anciano quiere verte.", "Visita el Dark Space al norte de la aldea y luego busca al Anciano escondido entre las flores."},

/* The Elder entrusted Will with the statue in the cave below. Flag $047 it_elder_statue_entrusted, VERIFIED-STATIC. */
{"18_itory_cave", "F:047", "The Elder said a statue lies in the cave below the village.", "Enter the cave below Itory. Psycho Dash into the wall where you see a flash.", "El Anciano dijo que hay una estatua en la cueva bajo la aldea.", "Entra en la cueva bajo Itory. Usa el Psycho Dash contra la pared donde veas un destello."},

/* Refinement: Psycho Dash not learned yet. Flag $510 sys_will_psycho_dash_unlocked, VERIFIED-RUNTIME. */
{"18_itory_cave.dash", "F:047 !F:510", "You'll need a faster move to break through.", "Visit the Dark Space north of Itory to learn the Psycho Dash, then go to the cave below.", "Te hará falta un movimiento más rápido.", "Visita el Dark Space al norte de Itory para aprender el Psycho Dash y luego ve a la cueva."},

/* Incan Statue A in hand. Flag $02D it_cave_statue_a_item_given, VERIFIED-STATIC. */
{"19_statue_a", "F:02D", "You found the statue. Show it to the Elder.", "Go back up to the Elder among the flowers and talk to him.", "Has encontrado la estatua. Enséñasela al Anciano.", "Vuelve con el Anciano, entre las flores, y habla con él."},

/* The Elder told the Larai Cliff legend. Flag $044 it_elder_legend_heard, VERIFIED-RUNTIME. */
{"20_legend", "F:044", "Lilly may know what to do next.", "Go to Lilly's house in Itory and talk to her.", "Puede que Lilly sepa qué hacer ahora.", "Ve a la casa de Lilly en Itory y habla con ella."},

/* Lilly and Kara agreed to visit the Moon Tribe. Flag $037 it_lily_house_departure_done, VERIFIED-STATIC. */
{"21_moon_tribe", "F:037", "Lilly is taking you to the Moon Tribe.", "Go to the tribe's camp and talk to the shadowy figures there.", "Lilly te lleva con la Tribu de la Luna.", "Ve al campamento de la tribu y habla con las figuras en sombra."},

/* Moon Tribe met; the camp gate is open. Flag $049 it_moon_camp_gate_opened, VERIFIED-RUNTIME. */
{"22_moon_cave", "F:049", "The second statue is in the cave below the camp.", "Enter the cave under the camp and beat every enemy before time runs out. Grab orbs after the last one.", "La segunda estatua está en la cueva bajo el campamento.", "Entra en la cueva y vence a todos los enemigos antes de que se acabe el tiempo."},

/* Incan Statue B in hand. Flag $048 it_moon_cave_statue_b_item_given, VERIFIED-STATIC. */
{"23_statue_b", "F:048", "You have both statues. Talk to Lilly.", "Talk to Lilly at the Moon Tribe camp. She knows where to go next.", "Ya tienes las dos estatuas. Habla con Lilly.", "Habla con Lilly en el campamento de la Tribu de la Luna. Ella sabe adónde ir."},

/* Lilly saw Statue B; the Itory exit now offers the ruins. Flag $04A it_moon_camp_ruins_trip_started, VERIFIED-RUNTIME. */
{"24_to_ruins", "F:04A", "Next stop: the Incan Ruins.", "Leave Itory and pick the Incan Ruins on the world map.", "Próxima parada: las Ruinas Incas.", "Sal de Itory y elige las Ruinas Incas en el mapa."},

/* At the ruins entrance with Kara and Lilly. Flag $04B ir_entrance_kara_catchup_done, VERIFIED-RUNTIME. */
{"25_ruins", "F:04B", "Explore the ruins and look for ways past blocked doors.", "A chest out on the cliffs holds a block. Fit it into the matching hole near the spike pit.", "Explora las ruinas y busca cómo pasar las puertas cerradas.", "Un cofre en los acantilados guarda un bloque. Encájalo en el hueco que hay junto al foso de pinchos."},

/* Refinement: holding the Blue Block (item $07), not placed. Flag $02F ir_entryway_block_placed, VERIFIED-RUNTIME. */
{"25_ruins.block", "F:04B I:07 !F:02F", "That block fits a hole you've seen.", "Equip the Blue Block and use it at the diamond-shaped hole by the spike pit.", "Ese bloque encaja en un hueco que ya has visto.", "Equipa el bloque azul y úsalo en el hueco con forma de rombo junto al foso de pinchos."},

/* Block placed. Flag $02F ir_entryway_block_placed, VERIFIED-RUNTIME. */
{"26_ruins_deep", "F:02F", "Keep pushing deeper into the ruins.", "Psycho Dash through statues in the way. Push gold statues onto gold tiles, then step on the last tile.", "Sigue avanzando por las ruinas.", "Rompe estatuas con el Psycho Dash. Empuja las doradas a las baldosas doradas y pisa la última."},

/* Four-plate gate open. The Elder's legend spoke of Larai Cliff. Flag $03C ir_plate_puzzle_solved, VERIFIED-STATIC. */
{"27_larai", "F:03C", "The cliff in the Elder's legend is close.", "Become Freedan at the Dark Space ahead, then step outside onto Larai Cliff and listen.", "El acantilado de la leyenda del Anciano está cerca.", "Conviértete en Freedan en el Dark Space y sal al acantilado de Larai a escuchar."},

/* Wind Melody received. Flag $032 ir_wind_melody_given, VERIFIED-STATIC. */
{"28_wind", "F:032", "The Wind Melody can wake something in the ruins.", "As Will, play the Wind Melody in the room full of gold tiles. Stand on the glowing tile until a door opens.", "La melodía del viento puede despertar algo en las ruinas.", "Como Will, toca la melodía del viento en la sala de baldosas doradas. Quédate en la que brille."},

/* Refinement: on the cliff with the statue slots (scene $1E), still holding Statue A (item $03). */
{"28_wind.slot_a", "F:032 S:1E I:03", "The statues belong somewhere on this cliff.", "Place both Incan Statues in the slots on this cliffside.", "Las estatuas van en algún lugar de este acantilado.", "Coloca las dos estatuas incas en los huecos de este acantilado."},

/* Refinement: same room, still holding Statue B (item $04). */
{"28_wind.slot_b", "F:032 S:1E I:04", "The statues belong somewhere on this cliff.", "Place both Incan Statues in the slots on this cliffside.", "Las estatuas van en algún lugar de este acantilado.", "Coloca las dos estatuas incas en los huecos de este acantilado."},

/* Both statues placed. Flags $030 / $031 ir_cliff_back_statue_a/b_placed, VERIFIED-RUNTIME. */
{"29_wind_ride", "F:030 F:031", "The statues are set. Let the wind carry you.", "Become Freedan at the Dark Space, then stand on the tile between the three pillars on the left.", "Las estatuas están en su sitio. Deja que el viento te lleve.", "Conviértete en Freedan en el Dark Space y pisa la baldosa entre los tres pilares de la izquierda."},

/* Castoth beaten; the party is on the Gold Ship. Flag $11F ir_castoth_defeated, VERIFIED-STATIC. */
{"30_gold_ship", "F:11F", "You're aboard a golden ship. Meet its crew.", "Talk to the Queen inside the ship, then climb up to the crow's nest.", "Estás a bordo de un barco dorado. Conoce a su tripulación.", "Habla con la reina dentro del barco y luego sube a la cofa."},

/* The ship left the cave. Flag $04F gs_crows_nest_guard_talked, VERIFIED-STATIC. */
{"31_ship_light", "F:04F", "The ship is out in the light. Search below deck.", "Open the chest below deck, then lie down in the bed inside to rest.", "El barco ha salido a la luz. Busca bajo cubierta.", "Abre el cofre bajo cubierta y luego túmbate en la cama a descansar."},

/* Statue ceremony done; the bed now works. Flag $0F8 gs_mystic_statue_ceremony_done, VERIFIED-RUNTIME. */
{"32_ship_rest", "F:0F8", "Time to get some rest.", "Lie down in the bed inside the ship. When you wake, talk to everyone and visit the Queen's throne.", "Es hora de descansar un poco.", "Túmbate en la cama del barco. Al despertar, habla con todos y ve al trono de la reina."},

/* Woken in the wrecked ship. Flag $050 gs_wreck_interior_wakeup_done, VERIFIED-RUNTIME. */
{"33_wreck", "F:050", "Something is very wrong with this ship.", "Look around the ship's interior, then head out onto the deck.", "Algo va muy mal en este barco.", "Mira por el interior del barco y luego sal a cubierta."},

/* Seth screamed; the deck is next. Flag $051 gs_wreck_seth_cry_heard, VERIFIED-STATIC. */
{"34_seth", "F:051", "That was Seth! Get to the deck.", "Hurry out onto the deck and fight off what's attacking.", "¡Era Seth! Sal a cubierta.", "Corre a la cubierta y defiéndete de lo que ataca."},

/* Refinement: adrift on the raft with Kara (scene $2F). Yak roast ($0A) was picked up in the castle. */
{"34_seth.raft", "F:051 S:2F", "You're adrift with Kara. Stay alive.", "Talk to Kara and eat food from your inventory when you're hungry. Later, knock fish onto the raft and eat them.", "Vas a la deriva con Kara. Sobrevive.", "Habla con Kara y come algo del inventario cuando tengas hambre. Más tarde, echa peces a la balsa."},

/* Refinement: washed ashore at the seaside house (scenes $30-$31). */
{"34_seth.shore", "F:051 S:30-31", "You've washed ashore. Find out where you are.", "Talk to the people in the house and to Kara.", "Has llegado a la costa. Averigua dónde estás.", "Habla con la gente de la casa y con Kara."},

/* Told that Freejia lies to the north. Flag $076 fr_oakton_rescuer_briefing_done, VERIFIED-STATIC. */
{"35_to_freejia", "F:076", "Freejia lies to the north.", "Talk to Kara, then set out for Freejia on the world map.", "Freejia está al norte.", "Habla con Kara y luego ve a Freejia por el mapa."},

/* Arrived in Freejia. Flag $064 fr_freejia_arrival_intro_done, VERIFIED-RUNTIME. */
{"36_freejia", "F:064", "You made it to Freejia. Kara knows where to stay.", "Follow Kara and the guide to the hotel.", "Has llegado a Freejia. Kara sabe dónde alojarse.", "Sigue a Kara y al guía hasta el hotel."},

/* Kara and Lilly reunited at the hotel. Flag $058 fr_hotel_reunion_done, VERIFIED-RUNTIME. */
{"37_freejia_search", "F:058", "Not all your friends are safe. Ask around town.", "Visit the labor camp at the back of town and ask to look at the laborers.", "No todos tus amigos están a salvo. Pregunta por el pueblo.", "Visita el campo de trabajo del fondo del pueblo y pide ver a los trabajadores."},

/* Sam said Erik is held in a back-street house. Flag $066 fr_sam_erik_location_heard, VERIFIED-STATIC. */
{"38_erik", "F:066", "Erik is held in a house on a back-street corner.", "Find the locked house in the back alley and break its door down.", "Erik está encerrado en una casa de una callejuela.", "Busca la casa cerrada del callejón de atrás y derriba la puerta."},

/* Erik freed; the world map offers the Diamond Mine. Flag $065 fr_erik_rescued_done, VERIFIED-RUNTIME. */
{"39_to_mine", "F:065", "Erik told you about the Diamond Mine.", "Leave Freejia and pick the Diamond Mine on the world map.", "Erik te habló de la Mina de Diamantes.", "Sal de Freejia y elige la Mina de Diamantes en el mapa."},

/* Inside the mine. Flag $06A dm_mine_entrance_intro_done, VERIFIED-RUNTIME. */
{"40_mine", "F:06A", "Search the mine and help the laborers.", "Strike the chains of trapped laborers to free them. Psycho Dash cracked walls, and look for Dark Space.", "Recorre la mina y ayuda a los trabajadores.", "Golpea las cadenas para liberar a los trabajadores. Usa el Psycho Dash en las paredes y busca el Dark Space."},

/* Refinement: holding the Elevator Key (item $0F), elevator not yet opened. Flag $069 dm_elevator_key_used, VERIFIED-STATIC. */
{"40_mine.elevator", "F:06A I:0F !F:069", "A laborer gave you a key.", "Use the Elevator Key on the elevator near the mine entrance.", "Un trabajador te dio una llave.", "Usa la llave del ascensor en el ascensor de cerca de la entrada."},

/* Elevator opened. Flag $069 dm_elevator_key_used, VERIFIED-STATIC. */
{"41_mine_deep", "F:069", "Explore below the elevator.", "Search both paths down. Free the laborer on one; check by the skeleton on the other. Open the locked door.", "Explora bajo el ascensor.", "Recorre los dos caminos. Libera al trabajador de uno y mira junto al esqueleto del otro. Abre la puerta."},

/* Refinement: both foyer keys used, Memory Melody not yet given. Flags $05B / $05C dm_foyer_door_key_a/b_used VERIFIED-RUNTIME, $05E VERIFIED-STATIC. */
{"41_mine_deep.door", "F:05B F:05C !F:05E", "The door is open.", "Free the laborers behind the door and talk to them.", "La puerta está abierta.", "Libera a los trabajadores de detrás de la puerta y habla con ellos."},

/* Sam gave the Memory Melody. Flag $05E dm_sam_memory_melody_given, VERIFIED-STATIC. */
{"42_memory", "F:05E", "Sam's song may bring back a lost memory.", "Go back to the hotel in Freejia and play the Memory Melody for the friend who can't remember.", "La canción de Sam puede devolver un recuerdo.", "Vuelve al hotel de Freejia y toca la melodía de la memoria al amigo que no recuerda."},

/* Memory restored at the hotel. Flag $068 fr_hotel_lance_memory_restored, VERIFIED-RUNTIME. */
{"43_after_memory", "F:068", "Your friend remembers again. Plan your next move.", "Talk to Erik at the hotel, then go where he suggests.", "Tu amigo ha recuperado la memoria. Planead el siguiente paso.", "Habla con Erik en el hotel y ve adonde te sugiera."},

/* Refinement: in Neil's cottage (scene $49) before leaving for Nazca. Flag $06D VERIFIED-STATIC. */
{"43_after_memory.neil", "F:068 S:49 !F:06D", "Neil has plenty of inventions here.", "Look at the inventions around the room, then talk to Neil.", "Neil tiene aquí muchos inventos.", "Mira los inventos de la habitación y luego habla con Neil."},

/* Party left for the Nazca plain. Flag $06D na_cottage_party_left_for_nazca, VERIFIED-STATIC. */
{"44_nazca", "F:06D", "Explore the Nazca plain and talk to everyone.", "Chase the shadow at the bottom left, tell Neil it's the left foot, then search that spot.", "Explora la llanura de Nazca y habla con todos.", "Persigue la sombra de abajo a la izquierda, dile a Neil que es el pie izquierdo y busca ahí."},

/* Arrived in the Sky Garden. Flag $06B sg_garden_arrival_narration_seen, VERIFIED-RUNTIME. */
{"45_sky_garden", "F:06B", "The floor slots in the main area need filling.", "Each of the four paths hides a ball for the slots. Jump off ledges to reach the underside.", "Hay que llenar los huecos del suelo de la zona central.", "Cada uno de los cuatro caminos esconde una bola. Salta de los bordes para llegar a la cara inferior."},

/* Refinement: all four pedestals filled, boss not beaten. Flags $060-$063 VERIFIED-RUNTIME, $501 sg_viper_reward_claimed VERIFIED-RUNTIME. */
{"45_sky_garden.stairs", "F:060 F:061 F:062 F:063 !F:501", "All four slots are filled.", "Climb the stairs in the main area.", "Los cuatro huecos están llenos.", "Sube la escalera de la zona central."},

/* Arrived in the Seaside Palace. Flag $06E sp_arrival_monologue_seen, VERIFIED-RUNTIME. */
{"46_palace", "F:06E", "You're in a strange palace. Find your friends.", "Kara is in a room to the right. Lilly is farther down, all the way to the right.", "Estás en un palacio extraño. Busca a tus amigos.", "Kara está en una sala a la derecha. Lilly está más abajo, al fondo a la derecha."},

/* Lilly is in Will's pocket. Flag $06F sp_lilly_pocket_scene_done, VERIFIED-STATIC. */
{"47_palace_lilly", "F:06F", "Lilly can open things for you.", "Search the lower floors for a room full of coffins and have Lilly open them.", "Lilly puede abrirte cosas.", "Busca en los pisos de abajo una sala llena de ataúdes y pide a Lilly que los abra."},

/* Refinement: the voice named the Purification Stone; stone coffin still shut. Flags $073 VERIFIED-STATIC, $13B sp_stone_coffin_opened VERIFIED-STATIC. */
{"47_palace_lilly.coffin", "F:073 !F:13B", "The voice spoke of a stone in this palace.", "In the room full of coffins, have Lilly open the coffin on the left.", "La voz habló de una piedra en este palacio.", "En la sala de los ataúdes, pide a Lilly que abra el de la izquierda."},

/* Refinement: stone coffin open, fountain not purified. Flag $070 sp_fountain_purified_done, VERIFIED-RUNTIME. */
{"47_palace_lilly.fountain", "F:13B !F:070", "The voice said the fountain is in the basement.", "Take the Purification Stone down to the fountain in the basement and use it there.", "La voz dijo que la fuente está en el sótano.", "Lleva la piedra purificadora a la fuente del sótano y úsala allí."},

/* Fountain purified; the people are freed. Flag $070 sp_fountain_purified_done, VERIFIED-RUNTIME. */
{"48_palace_key", "F:070", "The palace has changed. Someone here may help you.", "From the Dark Space by the entrance, go down, then left and down again. A man there has a key.", "El palacio ha cambiado. Alguien aquí puede ayudarte.", "Desde el Dark Space de la entrada, baja, ve a la izquierda y baja otra vez. Allí un hombre tiene una llave."},

/* Seaside Palace key received. Flag $085 sp_villager_palace_key_given, VERIFIED-STATIC. */
{"49_palace_door", "F:085", "That key opens a door in the palace.", "Use the key on the door beside the Dark Space on the top floor.", "Esa llave abre una puerta del palacio.", "Usa la llave en la puerta junto al Dark Space del piso de arriba."},

/* Door to the passage opened. Flag $138 sp_mu_passage_door_open, VERIFIED-RUNTIME. */
{"50_to_mu", "F:138", "The door is open. Follow the passage beyond.", "Follow the long passageway all the way to its end.", "La puerta está abierta. Sigue el pasadizo.", "Recorre el largo pasadizo hasta el final."},

/* Arrived in Mu. Flag $077 mu_arrival_monologue_seen, VERIFIED-RUNTIME. */
{"51_mu", "F:077", "Explore Mu. The water blocks many paths.", "Where the gazes of two statues cross, search the floor. Bring what you find to the room with pedestals.", "Explora Mu. El agua corta muchos caminos.", "Busca en el suelo donde se cruzan las miradas de dos estatuas. Lleva lo que encuentres a la sala de pedestales."},

/* Refinement: first Statue of Hope taken, not placed. Flags $079 VERIFIED-STATIC, $07B mu_hope_statue_west_placed VERIFIED-RUNTIME. */
{"51_mu.statue", "F:079 !F:07B", "You found a Statue of Hope.", "Place it on the empty pedestal in the room with pedestals, then leave and look at the water.", "Has encontrado una estatua de la esperanza.", "Ponla en el pedestal vacío de la sala de pedestales, sal y mira el agua."},

/* Water half drained. Flag $07B mu_hope_statue_west_placed, VERIFIED-RUNTIME. */
{"52_mu_lower", "F:07B", "The water dropped. New areas are open.", "Explore the lower areas. A Dark Space down there has a new move for Will.", "El agua ha bajado. Hay zonas nuevas abiertas.", "Explora las zonas de abajo. Un Dark Space te enseñará un movimiento nuevo."},

/* Psycho Slider learned. Flag $511 sys_will_psycho_slider_unlocked, VERIFIED-RUNTIME. */
{"53_mu_slider", "F:511", "Use the Psycho Slider on low holes in walls.", "Slide through wall holes, find the second Statue of Hope where two gazes cross, and take it to the pedestals.", "Usa el Psycho Slider en los huecos bajos de las paredes.", "Deslízate por los huecos, busca la segunda estatua donde se cruzan dos miradas y llévala a los pedestales."},

/* Refinement: second statue taken, not placed. Flags $07F VERIFIED-STATIC, $07E mu_hope_statue_east_placed VERIFIED-RUNTIME. */
{"53_mu_slider.statue", "F:07F !F:07E", "You have the second Statue of Hope.", "Place it on the second pedestal in the room with pedestals.", "Tienes la segunda estatua de la esperanza.", "Ponla en el segundo pedestal de la sala de pedestales."},

/* Water drained. Flag $07E mu_hope_statue_east_placed, VERIFIED-RUNTIME. */
{"54_mu_drained", "F:07E", "Mu is drained. Search places you couldn't reach.", "Open the chests in newly reachable rooms, then find the altar room with two pedestals.", "Mu se ha vaciado. Busca donde antes no llegabas.", "Abre los cofres de las salas nuevas y luego busca la sala del altar con dos pedestales."},

/* Refinement: holding a Rama Statue (item $13), second pedestal still empty. Flag $081 mu_rama_statue_second_placed, VERIFIED-RUNTIME. */
{"54_mu_drained.rama", "F:07E I:13 !F:081", "The Rama Statues belong in the altar room.", "Place both Rama Statues on the pedestals of the altar room, then talk to those there.", "Las estatuas de Rama van en la sala del altar.", "Pon las dos estatuas de Rama en los pedestales de la sala del altar y habla con quienes estén allí."},

/* King Rama's council is over. Flag $139 mu_rama_council_done, VERIFIED-STATIC. */
{"55_mu_onward", "F:139", "Press on from the altar room. Be ready for a fight.", "Go through the way past the altar. Turn into Freedan at a Dark Space first if you want more reach.", "Sigue desde la sala del altar. Prepárate para luchar.", "Pasa más allá del altar. Si quieres más alcance, conviértete antes en Freedan en un Dark Space."},

/* Refinement: the vampires' intro has played, fight not won. Flags $087 VERIFIED-STATIC, $502 mu_vampires_reward_claimed VERIFIED-STATIC. */
{"55_mu_onward.lair", "F:087 !F:502", "Erik needs you. Win this fight.", "Hit the vampires when their magic fades and back off when they pose. Then defuse the bomb.", "Erik te necesita. Gana esta pelea.", "Golpea a los vampiros cuando su magia se apague y aléjate cuando posen. Luego desactiva la bomba."},

/* Vampires beaten. Flag $502 mu_vampires_reward_claimed, VERIFIED-STATIC. */
{"56_tunnel", "F:502", "Follow the tunnel back to the surface.", "Walk through the long undersea tunnel until you come out on land.", "Sigue el túnel de vuelta a la superficie.", "Recorre el largo túnel submarino hasta salir a tierra firme."},

/* Arrived in Angel Village. Flag $075 av_entrance_arrival_scene_done, VERIFIED-RUNTIME. */
{"57_angel", "F:075", "Find your friends in the village. Someone is missing.", "Your friends are down the ladder on the right. Then take the left ladder down into the caverns.", "Busca a tus amigos en la aldea. Falta alguien.", "Tus amigos están bajando la escalera de la derecha. Luego baja por la izquierda a las cavernas."},

/* Refinement: in the cavern rooms, test not passed. Flag $089 av_ishtar_riddles_solved, VERIFIED-STATIC. */
{"57_angel.caverns", "F:075 S:6D-74 !F:089", "Follow the caverns to their end.", "At a dead end, examine walls where candle flames or your hair blow. Slide through low holes.", "Sigue las cavernas hasta el final.", "En un callejón sin salida, examina la pared donde se mueven las velas o tu pelo."},

/* Refinement: inside the test rooms (scene $75), not passed. */
{"57_angel.test", "F:075 S:75 !F:089", "Spot the difference.", "Look at each first room, then point at what changed in the second one.", "Busca la diferencia.", "Mira bien cada primera sala y luego señala lo que ha cambiado en la segunda."},

/* Test passed; Ishtar's portrait speaks. Flag $089 av_ishtar_riddles_solved, VERIFIED-STATIC. */
{"58_portrait", "F:089", "You passed the test. Now help Kara.", "Talk to the portrait, sprinkle the Magic Dust on Kara's picture, then kiss it.", "Has superado la prueba. Ahora ayuda a Kara.", "Habla con el retrato, echa el polvo mágico sobre el cuadro de Kara y luego bésalo."},

/* Kara freed from the picture. Flag $08C av_kara_rescued_from_portrait, VERIFIED-STATIC. */
{"59_reunion", "F:08C", "Kara is free. Rejoin your friends.", "Go back to your friends in the guest annex of Angel Village.", "Kara está libre. Vuelve con tus amigos.", "Vuelve con tus amigos al anexo de invitados de la aldea."},

/* Annex reunion done; Neil offers to leave for Watermia. Flag $0A9 av_annex_reunion_done, VERIFIED-STATIC. */
{"60_to_watermia", "F:0A9", "Neil is ready to leave for Watermia.", "Talk to Neil in the annex and tell him you're ready to go.", "Neil está listo para ir a Watermia.", "Habla con Neil en el anexo y dile que estás listo."},

/* Arrived in Watermia. Flag $08D wa_arrival_cutscene_started, VERIFIED-RUNTIME. */
{"61_watermia", "F:08D", "Look around Watermia for Lance.", "Lance is in the house to the left of Luke's. Go see him there.", "Busca a Lance por Watermia.", "Lance está en la casa a la izquierda de la de Luke. Ve a verlo."},

/* Visited Lance's father; Lilly's birthday party is next. Flag $090 wa_lance_father_visit_done, VERIFIED-STATIC. */
{"62_party", "F:090", "Lilly's birthday party is about to start.", "Go back to Luke's house with Lance.", "La fiesta de cumpleaños de Lilly va a empezar.", "Vuelve a la casa de Luke con Lance."},

/* Kara handed over Lance's Letter (item $16). Flag $092 wa_kara_lance_letter_given, VERIFIED-STATIC. */
{"63_letter", "F:092", "Lance left you a letter. Read it.", "Open the inventory and use Lance's Letter to read it.", "Lance te dejó una carta. Léela.", "Abre el inventario y usa la carta de Lance para leerla."},

/* Letter read; the Watermia exit offers the Great Wall. Flag $08E sys_lance_letter_read, VERIFIED-STATIC. */
{"64_to_wall", "F:08E", "Lance went to the Great Wall.", "Leave Watermia and pick the Great Wall on the world map.", "Lance se fue a la Gran Muralla.", "Sal de Watermia y elige la Gran Muralla en el mapa."},

/* On the Great Wall trail. Flag $09D gw_trail_intro_seen, VERIFIED-RUNTIME. */
{"65_wall", "F:09D", "Fight your way along the Great Wall.", "Block arrows or slide under them. Pick up anything flashing on the ground, and drop down the deep pit.", "Avanza luchando por la Gran Muralla.", "Bloquea las flechas o deslízate por debajo. Recoge lo que brille en el suelo y baja por el pozo."},

/* Refinement: Lilly has joined, Spin Dash not learned. Flags $093 VERIFIED-STATIC, $512 sys_will_spin_dash_unlocked VERIFIED-RUNTIME. */
{"65_wall.lilly", "F:093 !F:512", "Lilly is with you. Keep heading down.", "Drop down the pits past the middle door. A Dark Space below has a new move for Will.", "Lilly va contigo. Sigue bajando.", "Baja por los pozos junto a la puerta del medio. Un Dark Space te enseñará un movimiento nuevo."},

/* Refinement: Spin Dash learned, boss not beaten. Flags $512 VERIFIED-RUNTIME, $16A gw_sand_fanger_defeated VERIFIED-STATIC. */
{"65_wall.spin", "F:512 !F:16A", "Spin Dash clears big jump ramps.", "Charge a Psycho Dash, then tap L and R in turn. Use it over the ramps to the left and push on.", "El Spin Dash supera las rampas grandes.", "Carga un Psycho Dash y pulsa L y R por turnos. Así saltarás las rampas de la izquierda."},

/* Sand Fanger beaten. Flag $16A gw_sand_fanger_defeated, VERIFIED-STATIC. */
{"66_find_lance", "F:16A", "Lance must be close.", "Climb the ladder and keep going to find Lance.", "Lance debe de estar cerca.", "Sube por la escalera y sigue adelante hasta encontrar a Lance."},

/* Lance and Lilly reunited; Watermia's festival night. Flag $0C8 gw_inner_reunion_scene_done, VERIFIED-STATIC. */
{"67_glass", "F:0C8", "Back in Watermia, something is going on tonight.", "Wait by the gambling house raft for a lotus pad to a hidden raft. Talk to the man in the hat.", "En Watermia pasa algo esta noche.", "Espera junto a la balsa de la casa de juego a que un loto te lleve a otra balsa. Habla con el del sombrero."},

/* Glass game won. Flag $097 wa_glass_game_won, VERIFIED-STATIC. */
{"68_after_glass", "F:097", "You survived. Your friends are waiting.", "Go back to Luke's house and talk to Neil.", "Has sobrevivido. Tus amigos te esperan.", "Vuelve a la casa de Luke y habla con Neil."},

/* Arrived in Euro. Flag $0A5 eu_arrival_cutscene_played, VERIFIED-RUNTIME. */
{"69_euro", "F:0A5", "Explore Euro and talk to people.", "Find the house where two old men are arguing and talk to them.", "Explora Euro y habla con la gente.", "Busca la casa donde discuten dos ancianos y habla con ellos."},

/* Mt. Kress marked on the map; told to look for the Teapot. Flag $09F eu_mt_kress_marked_on_map, VERIFIED-RUNTIME. */
{"70_to_kress", "F:09F", "Look for the Teapot on Mt. Kress.", "Leave Euro and pick Mt. Kress on the world map.", "Busca la tetera en el monte Kress.", "Sal de Euro y elige el monte Kress en el mapa."},

/* Mt. Kress entered. Flag $0A7 mt_kress_intro_seen, VERIFIED-RUNTIME. */
{"71_kress", "F:0A7", "Climb Mt. Kress and find the Teapot.", "Spin Dash up the vine ramp to a Dark Space. Chests hold Mushroom Drops for the broken vines.", "Sube el monte Kress y encuentra la tetera.", "Usa el Spin Dash en la rampa de lianas hasta un Dark Space. Los cofres tienen gotas de seta."},

/* Refinement: holding Mushroom Drops (item $1A). */
{"71_kress.drops", "F:0A7 I:1A", "Mushroom Drops regrow broken vines.", "Use the Mushroom Drops where you see a broken vine, then climb on.", "Las gotas de seta reparan las lianas rotas.", "Usa las gotas de seta donde veas una liana rota y sigue subiendo."},

/* Refinement: Teapot (item $19) in hand, not used yet. Flag $0A8 eu_teapot_used_in_mansion, VERIFIED-RUNTIME. */
{"71_kress.teapot", "I:19 !F:0A8", "You found the Teapot.", "Take it back to Euro and use it near Neil in the Rolek mansion.", "Tienes la tetera.", "Llévala a Euro y úsala cerca de Neil en la mansión Rolek."},

/* Teapot used in the mansion. Flag $0A8 eu_teapot_used_in_mansion, VERIFIED-RUNTIME. */
{"72_after_teapot", "F:0A8", "Neil needs his friends right now.", "Talk to Neil in the Rolek mansion, then rest in the guest room.", "Neil necesita a sus amigos ahora.", "Habla con Neil en la mansión Rolek y luego descansa en el cuarto de invitados."},

/* Morning scene over; Kara proposes going west to Ankor Wat. Flag $0AB eu_hamlet_morning_scene_done, VERIFIED-RUNTIME. */
{"73_go_west", "F:0AB", "Kara wants to head west to Ankor Wat.", "Talk to Kara in the guest room and set off.", "Kara quiere ir al oeste, a Ankor Wat.", "Habla con Kara en el cuarto de invitados y poneos en marcha."},

/* Arrived in the Natives' Village. Flag $0AC nv_party_arrived_native_village, VERIFIED-RUNTIME. */
{"74_natives", "F:0AC", "This village seems empty. Look inside the huts.", "Talk to Kara, then go into the empty hut and rest there.", "Esta aldea parece vacía. Mira dentro de las chozas.", "Habla con Kara, entra en la choza vacía y descansa allí."},

/* Hamlet scene over; Will's mother's voice spoke. Flag $0B2 nv_hamlet_cutscene_done, VERIFIED-RUNTIME. */
{"75_villagers", "F:0B2", "The villagers are back. Ask about the temple.", "Talk to the village boys. One of them will draw the temple on your map.", "Los aldeanos han vuelto. Pregunta por el templo.", "Habla con los niños de la aldea. Uno te dibujará el templo en el mapa."},

/* Temple drawn on the map. Flag $0B1 nv_temple_drawn_on_map, VERIFIED-RUNTIME. */
{"76_to_ankor", "F:0B1", "Ankor Wat is on your map now.", "Leave the village and pick Ankor Wat on the world map.", "Ankor Wat ya está en tu mapa.", "Sal de la aldea y elige Ankor Wat en el mapa."},

/* At Ankor Wat. Flag $0B3 aw_entrance_intro_seen, VERIFIED-RUNTIME. */
{"77_ankor", "F:0B3", "Make your way into the heart of the temple.", "Spin Dash up ramps and slide through holes. As Freedan, clear the inner rooms to reach a Dark Space.", "Avanza hasta el corazón del templo.", "Usa el Spin Dash en las rampas y deslízate por los huecos. Como Freedan, limpia las salas interiores."},

/* Refinement: blinded by the light in the shrine, glasses not found. Flags $0B7 aw_crystal_shrine_intro_seen VERIFIED-RUNTIME, $0BA VERIFIED-STATIC. */
{"77_ankor.light", "F:0B7 !I:1C !F:0BA", "The light is too bright to climb.", "Go back outside the main hall and search the ground for something to shield your eyes.", "La luz es demasiado fuerte para subir.", "Sal del salón principal y busca en el suelo algo que te proteja los ojos."},

/* Refinement: Black Glasses (item $1C) held, vision not seen. Flag $0BD aw_pinnacle_vision_seen, VERIFIED-STATIC. */
{"77_ankor.glasses", "I:1C !F:0BD", "With the glasses you can face the light.", "Equip the Black Glasses and climb floor by floor to the top. Talk to the spirit there.", "Con las gafas puedes mirar la luz.", "Equipa las gafas negras y sube piso a piso hasta arriba. Habla allí con el espíritu."},

/* Gorgon Flower received. Flag $0BE aw_gorgon_flower_given, VERIFIED-RUNTIME. */
{"78_gorgon", "F:0BE", "The Gorgon Flower can undo stone.", "Take it to the Natives' Village and use it on the villagers turned to stone.", "La flor Gorgona puede deshacer la piedra.", "Llévala a la aldea de los nativos y úsala en los aldeanos de piedra."},

/* All three statue girls restored; Kara offers the trip. Flag $0CF nv_gorgon_hut_statues_restored, VERIFIED-STATIC. */
{"79_to_dao", "F:0CF", "Kara can lead you to the labor trader's village.", "Talk to Kara in the hut and agree to travel.", "Kara puede llevarte a la aldea del tratante.", "Habla con Kara en la choza y acepta el viaje."},

/* Arrived in Dao. Flag $0B6 da_arrived_dao, VERIFIED-RUNTIME. */
{"80_dao", "F:0B6", "Look around Dao. Someone has been expecting you.", "Talk to the man outside your lodging for a package, then find Neil next door.", "Explora Dao. Alguien te estaba esperando.", "Habla con el hombre de fuera del alojamiento para recibir un paquete y busca a Neil al lado."},

/* Refinement: Jeweler Gem is in Dao town (scene $C3); Will has traded with him before. Flags $0E9 sys_jeweler_herb_given, $0EE sys_jeweler_dark_friar_given, both VERIFIED-STATIC. */
{"80_dao.jeweler", "F:0B6 S:C3 F:0E9 !F:0EE", "Jeweler Gem is in Dao too.", "He still trades rewards for Red Jewels. Visit him beside Neil's house.", "Jeweler Gem también está en Dao.", "Sigue dando premios a cambio de joyas rojas. Visítalo junto a la casa de Neil."},

/* Package (letter and father's journal) received and Neil met. Flags $0B8 VERIFIED-STATIC, $0B4 da_neil_reunion_seen VERIFIED-RUNTIME. UNSURE: where the Pyramid is first named was not traced. */
{"81_to_pyramid", "F:0B8 F:0B4", "Your father's journal will help you soon.", "From Dao, travel to the Pyramid on the world map. Keep the journal handy.", "El diario de tu padre te ayudará pronto.", "Desde Dao, viaja a la Pirámide por el mapa. Ten el diario a mano."},

/* Entrance foes beaten; a Dark Space opened. Flag $173 py_main_dark_space_open, VERIFIED-STATIC. */
{"82_pyramid", "F:173", "A Dark Space opened at the entrance.", "Enter it for a new form. Its Aura sinks you through stony floors to six doors below.", "Se abrió un Dark Space en la entrada.", "Entra para conseguir una forma nueva. Su aura te hunde por los suelos de piedra hasta seis puertas."},

/* Refinement: in the Pyramid rooms, puzzle unsolved. Flag $0D1 py_hieroglyph_puzzle_solved, VERIFIED-STATIC. */
{"82_pyramid.order", "F:173 S:CC-DB !F:0D1", "Each door below hides a tablet.", "Bring them to the room up top. Your father's journal shows the order to place them.", "Cada puerta esconde una tablilla.", "Llévalas a la sala de arriba. El diario de tu padre indica el orden."},

/* Hieroglyph puzzle solved; the main portal is active. Flag $0D1 py_hieroglyph_puzzle_solved, VERIFIED-STATIC. */
{"83_portal", "F:0D1", "There was a sound from the entrance.", "Step into the portal that appeared outside the puzzle room.", "Se oyó un ruido en la entrada.", "Entra en el portal que apareció fuera de la sala del puzle."},

/* Pyramid done; back in Dao. Flag $0D0 py_kara_scene_done, VERIFIED-RUNTIME. UNSURE: exact trigger of the Babel flight not traced. */
{"84_to_babel", "F:0D0", "The journey is nearly over.", "Talk to everyone in Dao. The way to the Tower of Babel opens from there.", "El viaje casi ha terminado.", "Habla con todos en Dao. Desde allí se abre el camino a la Torre de Babel."},

/* At the Tower of Babel. Flag $0D2 bt_entrance_monologue_seen, VERIFIED-RUNTIME. */
{"85_babel", "F:0D2", "Climb the Tower of Babel.", "Old foes wait behind its gates. Heal at the Dark Space between fights.", "Sube a la Torre de Babel.", "Te esperan viejos enemigos tras sus puertas. Cúrate en el Dark Space entre combates."},

/* Refinement: Crystal Ring (item $27) held, first gate shut. Flag $175 bt_crystal_gate_a_open, VERIFIED-RUNTIME. */
{"85_babel.ring", "F:0D2 I:27 !F:175", "The ring fell from your flute.", "Equip the Crystal Ring to pass through the barrier door.", "El anillo cayó de tu flauta.", "Equipa el anillo de cristal para cruzar la puerta con barrera."},

/* Fourth gate open. Flag $178 bt_crystal_gate_d_open, VERIFIED-RUNTIME. */
{"86_babel_upper", "F:178", "Keep climbing.", "Ride the elevator of light, then talk to the guardian outside to go higher.", "Sigue subiendo.", "Toma el ascensor de luz y habla con el guardián de fuera para subir más."},

/* Last gate open. Flag $179 bt_crystal_gate_e_open, VERIFIED-RUNTIME. UNSURE: route to Olman's ceremony not traced in detail. */
{"87_babel_top", "F:179", "Every guardian has fallen.", "Save at the Dark Space, then talk to the spirit and go through the door ahead.", "Todos los guardianes han caído.", "Guarda en el Dark Space, habla con el espíritu y cruza la puerta de delante."},

/* Last statue collected; Olman sends the party to the roof. Flag $0FD bt_olman_mystic_statue_collected, VERIFIED-STATIC. */
{"88_roof", "F:0FD", "Olman said to go to the roof.", "Save first if you can. Then head up to the roof of the tower.", "Olman dijo que subierais a la azotea.", "Guarda antes si puedes. Luego sube a la azotea de la torre."},

/* Final fight (scene $E8, comet lair). */
{"89_final", "S:E8", "Watch for the mouth to open.", "Strike the mouth when it opens. Use Aura to dodge what rains down.", "Atento a cuando se abra la boca.", "Golpea la boca cuando se abra. Usa el aura para esquivar lo que cae."},

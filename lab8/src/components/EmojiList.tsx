import { useState } from 'react';
import '../styles/EmojiList.css';
import { getRandomEmoji, type Emoji } from './getEmoji';

export default function EmojiList({ lightsOn }: { lightsOn: boolean }) {
    
    // Start with ONE random emoji in an array
    const [emojis, setEmojis] = useState<Emoji[]>([getRandomEmoji()]);

    // Add new emoji
    function addEmoji() {
        setEmojis(oldArray => [...oldArray, getRandomEmoji()]);
    }

    return (
        <section className="EmojiList">
            <h2>Emoji List</h2>

            <div className="list">
                {emojis.map(emoji => (
                    <span
                        key={emoji.id}
                        className="emoji"
                        style={{
                            boxShadow: lightsOn ? "none" : "0 0 .5em lime"
                        }}
                    >
                        {emoji.emoji}
                    </span>
                ))}
            </div>

            <button onClick={addEmoji}>Add Emoji</button>
        </section>
    );
}

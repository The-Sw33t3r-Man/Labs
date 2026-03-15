import '../styles/Lights.css';

type LightsProps = {
  lightsOn: boolean;
  toggleLights: () => void;
};

export default function Lights({ lightsOn, toggleLights }: LightsProps) {
  return (
    <section className={`Lights ${lightsOn ? 'light' : 'dark'}`}>
      {/* Show this only when lights are OFF */}
      {!lightsOn && <h2>Hey, Who Turned Out the Lights?</h2>}

      <button onClick={toggleLights}>Toggle Lights</button>
    </section>
  );
}
